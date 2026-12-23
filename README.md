# Mini Cyberdeck

A tiny, personal computer for my purse, built around custom apps I want to use.

Mini Cyberdeck is a Raspberry Pi-powered handheld project. I’m making it for fun and to put my coding skills to work: choosing the hardware, building the interface, and creating apps that feel personal and useful.

The goal is an offline-minded companion for everyday tasks. It can have useful features that need internet, but it is not meant for doomscrolling or endless feeds. I want it to encourage more intentional use while still being colorful, whimsical, and full of character.

The visual direction takes inspiration from early-2000s portable electronics: playful color, expressive app design, and lots of personality, without sacrificing usability.

## Current Apps

| App | What it does | Status |
|---|---|---|
| Aquarium LS / CyberdeckLauncher | Full-screen home screen for opening and managing the cyberdeck’s apps. Starts automatically with the Raspberry Pi desktop. | Functional |
| MiniNotes | Creates, edits, renames, saves, and deletes notes locally. | Functional |
| Settings / miniSystem | Displays device information and provides device settings. | Functional |
| MiniTerminal | Provides access to Linux commands on the Pi. | Needs further work |
| Music | Planned music-player app. | Planned |
| Files | Planned local file browser. | Planned |

The physical Home button returns from an app to Aquarium LS with a short press. A long press on the launcher exits Aquarium LS and returns to Raspberry Pi OS.

## Raspberry Pi Setup

Aquarium LS currently runs on Raspberry Pi OS and starts automatically after the graphical desktop session loads. Raspberry Pi OS remains underneath it for development and maintenance.

See the [Raspberry Pi setup and recovery runbook](docs/runbook.md) for startup and recovery instructions.

## Project Goals

- Build a portable Raspberry Pi-powered cyberdeck with a touchscreen.
- Create a custom full-screen launcher for the device.
- Develop lightweight apps in C++ and Qt.
- Make the cyberdeck useful offline for everyday tasks.
- Add practical physical controls, including a dedicated Home button.
- Design apps that are playful and expressive while remaining usable.
- Learn through hands-on work with software, electronics, PCB design, and Linux.

## Technologies and Hardware

**Software**

- C++17
- Qt 6 Widgets
- CMake
- Raspberry Pi OS

**Hardware**

- Raspberry Pi Zero 2 W
- Touchscreen LCD
- PiSugar 3 Air power-management board
- Rechargeable LiPo battery
- Custom PCB, physical controls, and enclosure

## Development Roadmap

- [x] Build MiniNotes and implement note creation, editing, saving, renaming, and deletion.
- [x] Design MiniNotes’ interface and add its icons, typography, and notebook lines.
- [x] Complete CyberdeckLauncher navigation and app management.
- [x] Integrate the physical Home button.
- [x] Test the applications on Raspberry Pi OS.
- [x] Integrate the touchscreen and power hardware.
- [x] Configure Aquarium LS to launch automatically after startup.
- [ ] Resolve the current MiniTerminal issues.
- [ ] Build the Music app.
- [ ] Build the Files app.
- [ ] Finalize the enclosure and device assembly.

## Screenshots and Photos

Screenshots of the apps and photos of the physical cyberdeck will be added here as the project develops.
### Aquarium LS Launcher

![Aquarium LS launcher](docs/screenshots/cyberdeckLauncher.png)

### Applications

![MiniNotes](docs/screenshots/miniNotes.png)

![MiniTerminal](docs/screenshots/miniTerminal.png)

![MiniSystem](docs/screenshots/miniSystem.png)

## Hardware

This photo shows the individual components used in the Mini Cyberdeck build. The custom pcb, pi sugar air 3, raspberry pi zero 2w, 3.7V 4000mAh LiPo Battery, lcd, and stylus pen.

![Mini Cyberdeck components](docs/screenshots/list_of_components.jpg)

---

*Made in my spare time with lots of tears and struggles ♡*
