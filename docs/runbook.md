# Raspberry Pi startup and recovery

## What this config does

Labwc starts Aquarium LS automatically when the `cyberdeck` user’s graphical
desktop session starts. Aquarium LS runs on top of Raspberry Pi OS.

## Requirements

- Raspberry Pi OS with the Labwc desktop session.
- Desktop autologin enabled.
- Aquarium LS built at:
  `~/aquarium_ls/miniCyberdeck_APPS/CyberdeckLauncher/build/CyberdeckLauncher`

## Install autostart

From the repository root on the Pi:

```bash
mkdir -p ~/.config/labwc
cp deploy/labwc/autostart ~/.config/labwc/autostart
chmod +x ~/.config/labwc/autostart