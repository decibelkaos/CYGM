# Troubleshooting

Start with the simple things. Most first-boot problems are board selection, USB cable, Wi-Fi, or account setup.

| Symptom | What to check |
| --- | --- |
| Browser flasher can't see the board | Use a USB data cable; try another port and a compatible browser. |
| Screen works but touch doesn't | Verify the board is the **JC2432W328C capacitive** version. |
| No glucose readings | Check Wi-Fi, selected provider, credentials, and whether the provider's own app/site has current data. |
| Readings seem old | Compare **measurement timestamps**. A successful cloud fetch doesn't necessarily bring a new measurement. |
| LibreLinkUp sign-in trouble | Confirm LibreLinkUp itself works and update CYGM; the UK issue was confirmed fixed in [#2](https://github.com/decibelkaos/CYGM/issues/2). |
| Nightscout setup seems lost after power failure | Upgrade to at least v0.16.0; background in [#1](https://github.com/decibelkaos/CYGM/issues/1). |
| "CRITICAL LOW BATTERY" on USB with no battery fitted, then it switches off | v1.1.16 changes how the device decides a battery is fitted. It usually switches off too soon to update over Wi-Fi, so use the [USB installer](https://cygm.me/flash/), after checking that it offers v1.1.16 or later. This erases saved settings: have your Wi-Fi and CGM sign-in ready, and **write down your alarm settings and set them again**. |
| Plug symbol shows although a battery is fitted | From v1.1.16, a battery below about 7% when the device starts isn't recognised until it has been charged. There is no low-battery warning until then, and the device can switch off without notice, which stops its alarms. Charge it. A full battery can show the plug too, if the device was started on USB; that clears once the battery drops a little. |
| Screen dims while on USB power | See [#3](https://github.com/decibelkaos/CYGM/issues/3); changed in v1.1.16. |
| Reading age looks wrong on duplicate fetches | See [#5](https://github.com/decibelkaos/CYGM/issues/5); investigation and testing are ongoing. |

## Asking for help

Before opening an [issue](https://github.com/decibelkaos/CYGM/issues), note:

- CYGM firmware version.
- Board version and whether a battery is installed.
- Your selected provider.
- Exactly what happened and how to reproduce it.
- What you expected instead.

A photo of the screen can help, but remove identifiable information. Don't share your passwords, Nightscout tokens, or personal health information.

If CYGM shows an unexpected reading, use your official CGM app or receiver to check it before acting.
