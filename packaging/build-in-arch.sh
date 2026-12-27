#!/bin/bash
# Runs inside a clean archlinux:base-devel container. Usage: build-in-arch.sh VERSION
set -euo pipefail
name=plasma-taskbar-taskmanager-shortcut
pacman -Syu --noconfirm --needed pacman-contrib
useradd -m builder
echo 'builder ALL=(ALL) NOPASSWD: ALL' > /etc/sudoers.d/builder
install -d -o builder /build
install -o builder -m644 /src/PKGBUILD "/src/$name.install" /build/
cd /build
sed -i "s/^pkgver=.*/pkgver=$1/" PKGBUILD
sudo -u builder updpkgsums
sudo -u builder makepkg -s --noconfirm
# Install it the way the README says, and check the plugin's libraries resolve.
cp "$name-$1"-*-x86_64.pkg.tar.zst "/out/$name-x86_64.pkg.tar.zst"
pacman -U --noconfirm "/out/$name-x86_64.pkg.tar.zst"
pacman -Q "$name"
if ldd -r "/usr/lib/qt6/plugins/plasma/containmentactions/$name.so" | grep -E 'not found|undefined'; then exit 1; fi
