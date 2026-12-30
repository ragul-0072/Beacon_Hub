# Beacon Hub

An offline emergency communication hub built on an ESP32, for times when internet and mobile networks are down.

The ESP32 creates its own Wi-Fi network. People nearby join it and open Beacon in a phone browser, with no app to install.

## Features

- **Chat** with everyone connected to the hub
- Ask for help or offer help
- Report community issues
- Receive emergency and general announcements
- **Call** a volunteer Keeper over the local Wi-Fi
- Admin dashboard to manage the network

## How it works

- The ESP32 runs a Wi-Fi access point, a web server and a WebSocket server.
- The web pages are stored on the ESP32 itself.
- Chat and requests go through the hub. Call audio goes directly between phones.

## What you need

- An ESP32 development board and USB cable
- Arduino IDE with the ESP32 board package by Espressif
- The **WebSockets** library by Markus Sattler

Tested build: ESP32 core 2.0.9, WebSockets 2.7.3, ESP32 Dev Module with the default partition scheme.

## Setup

1. Clone this repository. Keep the folder name `Beacon_Hub`.
2. Open `Beacon_Hub.ino` in the Arduino IDE.
3. Install the WebSockets library from the Library Manager.
4. Select your board and port, then click **Upload**.
5. Optional: upload the `data` folder to LittleFS with a LittleFS upload tool to show the app icon.

## Use

1. Connect your phone to the `Beacon` Wi-Fi (password `Beacon8032`).
2. Open `http://192.168.4.1` in the browser.
3. Enter a name and join.

Demo codes: admin PIN `2000`, Keeper code `2001`. Change these and the Wi-Fi password before real use.

### Voice calls

Browsers may block the microphone on a plain `http` address. In Chrome on the phone:

1. Open `chrome://flags/#unsafely-treat-insecure-origin-as-secure`
2. Add `http://192.168.4.1`
3. Choose **Enabled**, then relaunch Chrome.

## Project files

| File | Purpose |
|---|---|
| `Beacon_Hub.ino` | Wi-Fi, web server, messaging and storage |
| `webpage.h` | Main web app |
| `call_page.h` | Calling page |
| `call_server.h`, `call_server.cpp` | Call setup |
| `data/beacon-icon.png` | App icon |

## Limitations

- This is a prototype, not a certified emergency system.
- Range is limited to the ESP32's Wi-Fi coverage.
- Only a few phones can connect at once (the WebSockets library allows 5 by default).

## Future enhancements

- **Multiple hubs:** link several ESP32 units to cover a wider area.
- **Long-range link:** add LoRa to send help requests between distant hubs.
- **Battery and solar power:** keep the hub running during power cuts.
- **Location sharing:** attach GPS coordinates to help requests.
- **More languages:** add support for local languages.
- **Better security:** set passwords and PINs on first start and add HTTPS, so calls work without browser changes.
- **More users:** use extra or more powerful hardware to support larger groups.
