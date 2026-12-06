# CYRUN Desktop

A retro desktop-style homebrew app for the Nintendo 3DS family, including New Nintendo 2DS XL.

## First build

This starter version provides:
- A desktop-style home screen on the bottom display
- A Start menu
- Notepad using the system software keyboard
- A simple calculator
- An About screen
- Touchscreen navigation
- START button to exit

## Build

The GitHub Actions workflow builds a `.3dsx` file with devkitPro/devkitARM and uploads it as an artifact.

The first milestone targets the Homebrew Launcher format. A CIA package, custom icon/banner, and more desktop apps can be added after the initial build is verified.

## Install

Download the `CYRUN-Desktop.3dsx` artifact from the successful GitHub Actions run and copy it to:

`/3ds/CYRUN-Desktop/CYRUN-Desktop.3dsx`

Launch it from Homebrew Launcher.

## Controls

- Tap desktop icons to open apps.
- Tap Start to open the app menu.
- Tap an item in the Start menu to launch it.
- Press START on the console to exit.

## Requirements

- New Nintendo 2DS XL or another compatible 3DS-family system
- Homebrew Launcher
- SD card
