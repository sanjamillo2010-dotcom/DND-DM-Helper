# GM Campaign Creation Helper

## Description

This tool helps you create **D&D 3.5e** campaigns, missions, NPCs, and encounters.

The application provides:

* A graphical user interface (GUI)
* A command-line mode (available from Terminal or Command Prompt)

To launch the application from the command line:

```bash
./DND_MG_Helper_GUI-'version'-'yourOS'
```

Supported systems:

* Linux
* Windows

---

# Features

## NPC Generator

The tool can generate NPCs with:

* Race
* Class
* First name
* Last name
* Sex
* Age
* Size
* Size category
* Level
* XP
* Alignment
* Divinity
* Abilities
* Armor Class (AC)
* Natural armor
* Armor equipment
* Shield equipment

---

## Encounter Creator (Version 1.4)

Version 1.4 introduces an encounter creation system.

Features:

* Create custom encounters
* Add creatures and NPCs
* Configure natural attacks
* Save encounter configurations
* Generate encounter information for campaigns

New files:

* `conf/encounter_conf.yaml`
* `Encounter/encounter`
* `Encounter/natural_attack`

---

# Creating an Executable

You can skip this section if a compiled executable is already available.

Executables are located in:

```
/Executable/yourOS
```

---

# Linux

## 1. Install dependencies

```bash
sudo apt install git cmake qt6-base-dev qt6-tools-dev qt6-tools-dev-tools libyaml-cpp-dev libxcb-cursor0
```

## 2. Clone the project

```bash
cd ~/Documents
git clone https://github.com/sanjamillo2010-dotcom/DND-DM-Helper.git
cd DND-DM-Helper/DND-DM-Helper_GUI
```

## 3. Open the project in Qt Creator

1. Open Qt Creator
2. Select:

```
File → Open File or Project
```

3. Open:

```
CMakeLists.txt
```

4. Click **Configure**

## 4. Build and run

* Click the hammer icon to build
* Click the green play button to run

## 5. Create a standalone executable

Copy the executable and configuration folder:

```bash
cp build/Desktop-Debug/DND_MG_Helper_GUI ~/Desktop/
cp -r conf/ ~/Desktop/conf/
chmod +x ~/Desktop/DND_MG_Helper_GUI
```

Run:

```bash
~/Desktop/DND_MG_Helper_GUI
```

The `conf` folder must remain next to the executable.

---

# Windows

## 1. Install dependencies

Install:

* Qt 6.7 with Qt Creator
  https://www.qt.io/download-qt-installer

* Git
  https://git-scm.com

* CMake
  https://cmake.org

## 2. Clone the project

Open Command Prompt:

```cmd
cd C:\Users\YourName\Documents
git clone https://github.com/sanjamillo2010-dotcom/DND-DM-Helper.git
cd DND-DM-Helper\DND-DM-Helper_GUI
```

## 3. Install yaml-cpp

Using vcpkg:

```cmd
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
bootstrap-vcpkg.bat
vcpkg install yaml-cpp
vcpkg integrate install
cd ..
```

## 4. Open the project in Qt Creator

1. Open Qt Creator
2. Open:

```
CMakeLists.txt
```

3. Configure the project

## 5. Configure vcpkg

In Qt Creator:

```
Projects → Build → CMake Configuration
```

Add:

```
CMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake
```

## 6. Build and run

* Click the hammer icon
* Click the green play button

## 7. Create a distributable executable

Open the Qt command prompt:

```
Qt 6.7 MinGW
```

Run:

```cmd
cd path\to\DND-DM-Helper_GUI\build\Desktop-Debug
windeployqt DND_MG_Helper_GUI.exe
```

Copy the generated folder together with:

```
conf/
```

The application can now be shared.

---

# Configuration

Configuration files are stored in:

```
/conf
```

---

# NPC Configuration

The main NPC configuration file is:

```
NPC_conf.yaml
```

You can customize:

## Races

Add or remove races.

The generator will automatically use the available entries.

Make sure each race entry is correctly configured.

## Classes

Add or remove classes.

The generator will use the configured classes.

## Names

Modify:

```
usualNames
```

to add or remove first names.

Modify:

```
usualLastNames
```

to add or remove family names.

## Divinity

Modify divinity entries.

Older versions had an issue where invalid divinity configuration could prevent startup. This has been improved in newer releases.

---

# Version 1.4 Changes

## New Features

* Added Encounter Creator
* Added Natural Attack system
* Added Custom Encounter Creator UI
* Added Main Menu UI
* Added new application styling
* Improved NPC generation
* Improved inventory handling
* Improved PDF export system

## New Configuration Files

Added:

```
conf/encounter_conf.yaml
```

## UI Improvements

Added:

```
ui/mainmenu.ui
ui/encounter_creator.ui
ui/custom_encounter_creator.ui
ui/style.qss
```

---

# License

See the repository license for usage information.

Repository:

https://github.com/sanjamillo2010-dotcom/DND-DM-Helper
