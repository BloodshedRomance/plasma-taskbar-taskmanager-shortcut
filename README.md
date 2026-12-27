# Plasma Taskbar Task Manager Shortcut

Right-click an empty part of the KDE Plasma 6 panel and pick **Task Manager**, like on Windows.
The usual panel entries stay, and the desktop menu is not changed.

It opens [Mission Center](https://missioncenter.io) if installed, otherwise Plasma System Monitor, or any app you choose.

## Use

Installing does not change your menu. Turn it on as your normal user (the panel reloads):

    plasma-taskbar-taskmanager-shortcut enable

### Switch from System Monitor to Mission Center

    sudo pacman -S mission-center
    plasma-taskbar-taskmanager-shortcut enable io.missioncenter.MissionCenter

### Switch back to System Monitor

    plasma-taskbar-taskmanager-shortcut enable org.kde.plasma-systemmonitor

### Use another app

Give its desktop file name without `.desktop`:

    plasma-taskbar-taskmanager-shortcut enable org.kde.kcalc

With no app name, `enable` picks Mission Center if it is installed, otherwise System Monitor.

### Turn it off

**Before uninstalling**, go back to the normal menu, or the panel will have no right-click menu:

    plasma-taskbar-taskmanager-shortcut disable

If the menu disappears after a Plasma update, rebuild the package and run `enable` again.

## Set up Mission Center like the Windows 11 Task Manager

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

These names are from Mission Center 1.2.0. Undo any of them with `gsettings reset $S <name>`, or all with
`gsettings reset-recursively $S`.

3. Make the panel menu open it: `plasma-taskbar-taskmanager-shortcut enable io.missioncenter.MissionCenter`
4. Bind Ctrl+Shift+Esc: open System Settings > Keyboard > Shortcuts, add Mission Center as an application,
   and give its launch action Ctrl+Shift+Esc.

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
