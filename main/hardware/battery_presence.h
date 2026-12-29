/*
 * battery_presence.h
 *
 * Decides from ADC samples whether a cell is fitted, and whether a low reading
 * may be believed. Plain C with no ESP-IDF includes, so a PC test compiles the
 * same code the device runs.
 */

#ifndef HARDWARE_BATTERY_PRESENCE_H
#define HARDWARE_BATTERY_PRESENCE_H

#include <stdbool.h>

#define BATTERY_LOW_VOLTAGE 3.2

// With no cell the node can sit dead quiet at 4.28V (the charger's open-circuit
// output), sit dead quiet near 3.0V, or float between with a large spread, and
// one board moves between all three. Other boards rest lower: 4.24V has been
// seen. A cell finishing its charge holds 4.13-4.21V for hours, and touches
// 4.28V briefly, so BATTERY_ABSENT_MIN_VOLTAGE has no room to come down.
#define BATTERY_ABSENT_MIN_VOLTAGE 4.22   // At or above this no cell is clamping the node
#define BATTERY_ABSENT_HOLD_VOLTAGE 4.15  // Once empty, stays empty down to here, until a cell is seen
#define BATTERY_ABSENT_MAX_VOLTAGE 3.0    // Below this the cell can't be powering us
#define BATTERY_ABSENT_NOISE_RAW   120    // Raw-count spread across one read = floating
#define BATTERY_ABSENT_CONFIRM     2      // Consecutive cycles before switching state

// A quiet low reading looks the same from a flat cell and from an empty
// connector, and ADC tolerance moves the empty one across any low threshold.
// Only a cell first seen at a healthy voltage is believed when it reads low.
#define BATTERY_CELL_PROVEN_VOLTAGE 3.35f  // a quiet reading at or above this, confirmed, proves a cell
#define BATTERY_CELL_STEP_VOLTAGE   0.35f  // more than a cell drops at once, unplugging a charger included

typedef struct {
    bool  present;         // Verdict; an assumption until `known`
    bool  known;           // One streak has reached BATTERY_ABSENT_CONFIRM
    bool  cell_proven;     // A healthy voltage was confirmed on this cell
    int   absent_streak;   // Consecutive samples that look like no cell
    int   present_streak;  // Consecutive samples that look like a cell
    int   low_streak;      // Consecutive believable samples at or below BATTERY_LOW_VOLTAGE
    float prev_volts;      // Last quiet sample, 0 = none
    bool  cell_seen;       // A cell was confirmed at some point since boot
} battery_presence_t;

#define BATTERY_PRESENCE_INIT { true, false, false, 0, 0, 0, 0.0f, false }

/** Feed one sample. Returns true when `present` changed. */
static inline bool battery_presence_update(battery_presence_t *s, float volts, int spread)
{
    bool was_present = s->present;

    // Quiet samples only: a noisy average between two levels would hide the jump.
    if (spread <= BATTERY_ABSENT_NOISE_RAW) {
        if (s->prev_volts > 0.0f &&
            s->prev_volts - volts > BATTERY_CELL_STEP_VOLTAGE &&
            volts < BATTERY_CELL_PROVEN_VOLTAGE) {
            s->cell_proven = false;
        }
        s->prev_volts = volts;
    }

    // A unit that has read empty since boot keeps that verdict through a small
    // drift. Once a cell has been seen the hold is off: a full cell can touch the
    // upper limit, and would then lose its percentage for hours.
    bool hold_absent = s->known && !s->present && !s->cell_seen;
    double absent_min = hold_absent ? BATTERY_ABSENT_HOLD_VOLTAGE : BATTERY_ABSENT_MIN_VOLTAGE;

    bool looks_absent = (volts >= absent_min) ||
                        (volts < BATTERY_ABSENT_MAX_VOLTAGE) ||
                        (spread > BATTERY_ABSENT_NOISE_RAW) ||
                        (!s->cell_proven && volts < BATTERY_CELL_PROVEN_VOLTAGE);
    if (looks_absent) {
        s->absent_streak++;
        s->present_streak = 0;
    } else {
        s->present_streak++;
        s->absent_streak = 0;
    }

    if (s->absent_streak >= BATTERY_ABSENT_CONFIRM) {
        s->known = true;
        s->present = false;
        s->cell_proven = false;
    } else if (s->present_streak >= BATTERY_ABSENT_CONFIRM) {
        s->known = true;
        s->present = true;
        s->cell_seen = true;
        if (volts >= BATTERY_CELL_PROVEN_VOLTAGE) s->cell_proven = true;
    }

    if (!looks_absent && volts <= BATTERY_LOW_VOLTAGE) {
        s->low_streak++;
    } else {
        s->low_streak = 0;
    }

    return s->present != was_present;
}

/** True when the device must shut down to protect the cell. */
static inline bool battery_presence_critical(const battery_presence_t *s)
{
    return s->known && s->present && s->cell_proven &&
           s->low_streak >= BATTERY_ABSENT_CONFIRM;
}

/** True when the low-battery beeps and red flash are allowed. */
static inline bool battery_presence_may_warn(const battery_presence_t *s)
{
    return s->known && s->present && s->cell_proven && s->absent_streak == 0;
}

#endif // HARDWARE_BATTERY_PRESENCE_H
