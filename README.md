# Windows-style Task Manager shortcut for Arch Linux (KDE Plasma 6)

Miss the Windows Task Manager on Arch Linux? This adds **Task Manager** to the KDE Plasma taskbar's right-click menu,
like on Windows 10 and 11. The usual panel entries stay, and the desktop menu is not changed.

It opens [Mission Center](https://missioncenter.io) if installed, otherwise Plasma System Monitor, or any app you choose.

<img src="https://raw.githubusercontent.com/BloodshedRomance/plasma-taskbar-taskmanager-shortcut/main/screenshots/task-manager-menu.png" width="620" alt="KDE Plasma 6 taskbar right-click menu on Arch Linux with the Windows-style Task Manager option highlighted">

### Before and after

<img src="https://raw.githubusercontent.com/BloodshedRomance/plasma-taskbar-taskmanager-shortcut/main/screenshots/before-after.png" width="736" alt="The Plasma taskbar menu before, without Task Manager, and after, with the Task Manager option highlighted">

## Install

For Arch Linux and Arch-based systems such as CachyOS and EndeavourOS, running Plasma 6. Pick one:

### From the AUR - Recommended

Your AUR helper will also keep it updated:

    paru -S plasma-taskbar-taskmanager-shortcut

### From GitHub - No AUR helper needed

Download the ready-made package from the [latest release](https://github.com/BloodshedRomance/plasma-taskbar-taskmanager-shortcut/releases/latest) and install it:

    curl -LO https://github.com/BloodshedRomance/plasma-taskbar-taskmanager-shortcut/releases/latest/download/plasma-taskbar-taskmanager-shortcut-x86_64.pkg.tar.zst
    sudo pacman -U ./plasma-taskbar-taskmanager-shortcut-x86_64.pkg.tar.zst

`pacman -Syu` does not update a package installed this way. To update, run the same two commands again.

## Use

**After installing, run this to enable it** (without `sudo`). Your taskbar will disappear for a moment while it reloads:

    plasma-taskbar-taskmanager-shortcut enable

### Switch from System Monitor to Mission Center - Windows 11 style

    sudo pacman -S mission-center
    plasma-taskbar-taskmanager-shortcut enable io.missioncenter.MissionCenter

### Switch back to System Monitor - Default

    plasma-taskbar-taskmanager-shortcut enable org.kde.plasma-systemmonitor

### Use another app - Optional

The menu entry can open any app you like. Use the app's desktop file name without `.desktop`. For example, this opens the calculator:

    plasma-taskbar-taskmanager-shortcut enable org.kde.kcalc

**The menu entry will still say "Task Manager"**, whichever app you choose. Only its icon and the app it opens change.

With no app name, `enable` picks Mission Center if it is installed, otherwise System Monitor.

### Turn it off

**Before uninstalling**, go back to the normal menu, or the panel will have no right-click menu:

    plasma-taskbar-taskmanager-shortcut disable

If the menu disappears after a Plasma update, rebuild the package and run `enable` again.

## Set up Mission Center like the Windows 11 Task Manager

This is what it looks like after the steps below (drive names covered):

<img src="https://raw.githubusercontent.com/BloodshedRomance/plasma-taskbar-taskmanager-shortcut/main/screenshots/mission-center-cpu.png" width="800" alt="Mission Center on Arch Linux set up like the Windows 11 Task Manager: a graph for every CPU core, with memory, drives, network and GPU in the sidebar">

1. Install it: `sudo pacman -S mission-center`
2. Close Mission Center if it is open, then run:

```bash
S=io.missioncenter.MissionCenter
gsettings set $S performance-page-cpu-graph 2                        # one CPU graph per logical core
gsettings set $S apps-page-merged-process-stats true                 # app totals include child processes
gsettings set $S apps-page-core-count-affects-percentages false      # CPU use is 0-100% of the whole CPU
gsettings set $S apps-page-remember-sorting true                     # keep the sort order
gsettings set $S apps-page-sorting-column-name cpu                   # sort by CPU...
gsettings set $S apps-page-sorting-order Descending                  # ...highest first
gsettings set $S apps-page-remember-column-order true                # keep the column order
gsettings set $S apps-page-hide-is-zero true                         # gray out zeros
gsettings set $S performance-show-network-virtual false              # hide Docker/virtual adapters
```

If a Docker or virtual adapter still shows up, restart Mission Center. Adapters created while it is open can appear anyway.

These names are from Mission Center 1.2.0. Undo any of them with `gsettings reset $S <name>`, or all with
`gsettings reset-recursively $S`.

3. Make the panel menu open it: `plasma-taskbar-taskmanager-shortcut enable io.missioncenter.MissionCenter`
4. Bind Ctrl+Shift+Esc: open System Settings > Keyboard > Shortcuts, add Mission Center as an application,
   and give its launch action Ctrl+Shift+Esc.

### Fix: Mission Center slows down or hangs when left open

If you leave Mission Center open for hours, it can use a full CPU core and gigabytes of memory, then stop responding.
The cause is [a GTK bug](https://gitlab.gnome.org/GNOME/gtk/-/issues/8493): while the Apps list is hidden, rows for closed programs
are never cleaned up. GTK 4.25 fixes it, but GTK 4.24 does not have the fix. Check yours with `pacman -Q gtk4`.

**Quick workaround:** close Mission Center and open it again.

**To keep it open on GTK 4.24**, build a patched GTK that only Mission Center uses. The rest of your system keeps the normal one:

    sudo pacman -S --needed --asdeps git base-devel meson glib2-devel sassc shaderc vulkan-headers wayland-protocols
    git clone https://github.com/BloodshedRomance/plasma-taskbar-taskmanager-shortcut.git
    cd plasma-taskbar-taskmanager-shortcut
    ./mission-center-fix/mission-center-gtk-fix install

Then close Mission Center and open it again. The panel menu, Ctrl+Shift+Esc and the start menu all use the patched version;
typing `missioncenter` in a terminal does not. To check that the running copy has the fix:

    ./mission-center-fix/mission-center-gtk-fix status

With the test program from the GTK bug report, updating a hidden list became about 20 times slower over 38,000 changes on
GTK 4.24.2. With the fix, the speed and memory use stayed flat.

It goes back to the system GTK by itself once you have GTK 4.25 or newer. You can then remove it:

    ./mission-center-fix/mission-center-gtk-fix uninstall

### Where things are

| Windows 11 | Mission Center |
| --- | --- |
| Performance | **Performance**: a live graph for the CPU, memory and each drive, network adapter and GPU. Click one for details. |
| Processes, Details | **Apps**: open apps first, then every process, with PID, CPU, memory, swap, drive, GPU and GPU memory. Expand an app to see its processes. |
| End task | Select a row in **Apps**, then **Stop**, or **Force Stop** if it does not respond. |
| Services | **Services** |

Click a column header to sort by it. Mission Center 1.2.0 did not show a per-process network column in testing.

## Build

    cmake -B build -DCMAKE_INSTALL_PREFIX=/usr
    cmake --build build
    sudo cmake --install build

Needs Plasma 6, KDE Frameworks 6, extra-cmake-modules and a C++20 compiler.

Based on the context menu plugin in KDE's plasma-workspace. LGPL-2.0-or-later. Not affiliated with KDE.
