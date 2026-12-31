# MagentaCharge

A kernel plugin that turns the PS button magenta while your PS Vita 1000 is on and charging.

The button has a blue and an orange LED. The Vita normally shows only the blue one while it is on. This plugin turns on the orange one too, and the two mix to magenta.

Unplugged, the button is blue as usual. In standby or with the console off, it lights up orange on the charger like before.

## Installation

1. Copy `magentacharge.skprx` to `ur0:tai/`.
2. Add this line under `*KERNEL` in `ur0:tai/config.txt`:

   ```
   ur0:tai/magentacharge.skprx
   ```

3. Reboot.

The plugin waits 10 seconds after boot before it touches the LEDs.

## Compatibility

- Only works on the PS Vita 1000. It does nothing on the Vita 2000 and PS TV.
- Tested on 3.65 Ensō.
- Don't use it together with noled, which keeps the blue LED off.

Magenta without a charger isn't possible with this plugin. None of the LED commands I tried turned the orange LED on while the Vita wasn't charging.

## Building

You need [VitaSDK](https://vitasdk.org) with the taihen package.

```
cmake -S . -B build
cmake --build build
```

## Credits

- [falkenhawk](https://github.com/falkenhawk/noled) for documenting the Vita's LED commands in noled
- [rereprep](https://github.com/rereprep/noled) for the original noled

## License

MIT, see [LICENSE](LICENSE).
