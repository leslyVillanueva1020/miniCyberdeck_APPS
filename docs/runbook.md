# Raspberry Pi startup and recovery

## What this config does

Labwc starts Aquarium LS automatically when the `cyberdeck` user’s graphical
desktop session starts. Aquarium LS runs on top of Raspberry Pi OS.

Autostart only starts the launcher. It does not pull code changes or rebuild
the applications.

## First-time setup

### 1. Prepare Raspberry Pi OS

Use Raspberry Pi OS with the Labwc desktop session. Aquarium LS needs a
graphical desktop; Raspberry Pi OS Lite does not provide one by default.

Enable desktop autologin for the `cyberdeck` user. On Raspberry Pi OS, open
`raspi-config` and select:

1. **System Options**
2. **Boot / Auto Login**
3. **Desktop Autologin**

### 2. Install the build tools and Qt

Open a terminal on the Pi and install the required packages:

```bash
sudo apt update
sudo apt install -y git cmake build-essential qt6-base-dev qt6-base-dev-tools
```

### 3. Clone the repository

Replace `<REPOSITORY_URL>` with the repository’s GitHub clone URL:

```bash
mkdir -p ~/aquarium_ls
git clone -b main <REPOSITORY_URL> ~/aquarium_ls/miniCyberdeck_APPS
cd ~/aquarium_ls/miniCyberdeck_APPS
```

### 4. Build all applications and the launcher

Build each application, then build the launcher.

Use `-j1` on a Raspberry Pi Zero 2 W or another computer that struggles with
parallel builds. Use `-j2` if the computer can handle two build jobs.

For a Raspberry Pi Zero 2 W or a computer using one build job:

```bash
cmake -S MiniNotes -B MiniNotes/build
cmake --build MiniNotes/build -j1

cmake -S miniTerminal -B miniTerminal/build
cmake --build miniTerminal/build -j1

cmake -S miniSystem -B miniSystem/build
cmake --build miniSystem/build -j1

cmake -S CyberdeckLauncher -B CyberdeckLauncher/build
cmake --build CyberdeckLauncher/build -j1
```

For a computer that can handle two build jobs, use these build commands
instead:

```bash
cmake -S MiniNotes -B MiniNotes/build
cmake --build MiniNotes/build -j2

cmake -S miniTerminal -B miniTerminal/build
cmake --build miniTerminal/build -j2

cmake -S miniSystem -B miniSystem/build
cmake --build miniSystem/build -j2

cmake -S CyberdeckLauncher -B CyberdeckLauncher/build
cmake --build CyberdeckLauncher/build -j2
```

### 5. Run Aquarium LS and check the apps

From the repository root, start the launcher:

```bash
./CyberdeckLauncher/build/CyberdeckLauncher
```

Open each app from the launcher and check that it starts and can return to the
launcher.

## Install autostart

After the launcher has been built, install the Labwc autostart file. From the
repository root on the Pi:

```bash
mkdir -p ~/.config/labwc
cp deploy/labwc/autostart ~/.config/labwc/autostart
chmod +x ~/.config/labwc/autostart
```

Reboot the Pi to check that Aquarium LS starts automatically after the
graphical desktop session begins.

## Update and rebuild the code

To get the latest code from `main`, open a terminal on the Pi and go to the
repository root:

```bash
cd ~/aquarium_ls/miniCyberdeck_APPS
git pull origin main
```

After pulling, rebuild all applications and the launcher using the commands
in **Build all applications and the launcher**. Choose `-j1` or `-j2` based
on what the Pi or computer can handle.

Then start the launcher and check that the apps work:

```bash
./CyberdeckLauncher/build/CyberdeckLauncher
```

## Recover autostart

If Aquarium LS does not start automatically, check that the launcher exists:

```bash
ls -l ~/aquarium_ls/miniCyberdeck_APPS/CyberdeckLauncher/build/CyberdeckLauncher
```

If the launcher is missing or the code has changed, follow **Update and
rebuild the code**.

If the Labwc autostart file needs to be restored, run the commands in
**Install autostart** from the repository root.
