# v0.0.4 — 2026-12-20

GitHub version checks use less RAM, and HTTPS works with Arduino-ESP32 4.

## Fixes and improvements

- Read release JSON directly from the HTTP response without buffering the entire body in a string.
- Use `getLatestReleaseMetadata()` for version checks and OTA asset selection. It keeps the release tag and web URL plus the asset IDs, names and download URLs.
- Log HTTP status, transfer or parser errors, and byte counts to help diagnose failed checks.
- Use the Arduino-ESP32 4 built-in CA bundle for release checks and firmware downloads by default. A PEM CA passed to `setCa()` takes precedence. Arduino-ESP32 3 continues to support `setCa()`.

## Validation

- Passed native regression tests for Arduino-ESP32 3 and 4 and compiled against 3.3.12 and 4.0.0 for ESP32 and ESP32-S3.
- Verified version checks on a Buderus ESP32 with both cores. Under Arduino-ESP32 4, the controller also downloaded and successfully wrote the firmware through the GitHub asset redirect.

## Installation

```ini
lib_deps =
    https://github.com/dewenni/ESP_Git_OTA.git#v0.0.4
```
