# VIA EEPROM Reset

QMK community module that lets VIA reset a keyboard to its firmware defaults. It handles VIA's `id_eeprom_reset` (0x0A) command as a full EEPROM clear, the same as pressing `EE_CLR` / `QK_CLEAR_EEPROM`: keymap, macros, layout options, RGB settings and every keyboard, user and module datablock (including `keebio/via_per_key_rgb`'s painted lighting and sleep timer) go back to their defaults.

[keebio/via-app](https://github.com/keebio/via-app) sends this command from **Configure → Save + Load → Reset to Defaults**.

## Why a module

Stock QMK only handles `id_eeprom_reset` when the firmware defines `VIA_EEPROM_ALLOW_RESET`, and even then it only resets the VIA keymap, macros and layout options. Lighting is left alone. Without that define the command comes back as `id_unhandled`.

## Behavior

1. The keyboard replies to the command (echoing it back) so the host knows it was accepted.
2. `VIA_EEPROM_RESET_DELAY_MS` (default 100 ms) later, it runs `eeconfig_disable()` and `soft_reset_keyboard()`.
3. On boot, QMK sees the invalid EEPROM and reinitializes everything with `eeconfig_init()`.

The keyboard disconnects from USB and reconnects. keebio/via-app reloads it when it comes back.

With `NO_RESET` defined, it calls `eeconfig_init()` in place instead of rebooting, like the `EE_CLR` keycode does.

## Adding it to a board

Add it to the VIA keymap's `keymap.json`:

```json
{
    "modules": ["keebio/via_eeprom_reset"]
}
```

## Notes

- The module defines `via_command_kb()`. A keyboard or keymap that also defines it will fail to link; merge the two by hand.
- On split boards only the half connected to USB (the master) is cleared, the same as `EE_CLR`. Boards that store handedness in EEPROM (`EE_HANDS`) can lose it, depending on the EEPROM driver; boards using a hand pin are unaffected.
- keebio/via-app falls back to resetting only the keymap and macros on firmware without this module, and tells the user lighting wasn't reset.
