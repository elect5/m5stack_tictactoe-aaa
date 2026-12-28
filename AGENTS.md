# Rules for AI agents

- The firmware is one file: `src/main.ino`. Build it with `pio run`. There are no automatic tests, so a clean build is the minimum check.
- Do not raise the `platform` version in `platformio.ini` without a test build. The `M5Core2` library fails with newer ESP32 tools.
- `archive/` is an older version. Do not edit it, and do not copy claims from its guides into the README.
- This repository is public. Do not commit local paths, personal data or keys.
- The README describes only what the firmware really does. If you change a control, update the table there.
