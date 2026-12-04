#!/usr/bin/env bash
# Installs the libraries needed to build sbtty.
# Usage: ./dependencies.sh [-y]   (-y: don't ask for confirmation)
set -euo pipefail

if command -v apt-get >/dev/null; then
    INSTALL=(sudo apt-get install -y)
    PACKAGES=(build-essential libmpv-dev libncurses-dev alsa-utils)
elif command -v pacman >/dev/null; then
    INSTALL=(sudo pacman -S --needed --noconfirm)
    PACKAGES=(base-devel mpv ncurses alsa-utils)
elif command -v dnf >/dev/null; then
    INSTALL=(sudo dnf install -y)
    PACKAGES=(gcc make mpv-libs-devel ncurses-devel alsa-utils)
else
    echo "❌ Unsupported package manager: install a C compiler, make, libmpv and ncurses yourself." >&2
    exit 1
fi

echo "📦 Packages to install: ${PACKAGES[*]}"
if [[ "${1:-}" != "-y" ]]; then
    answer=""
    if [[ -r /dev/tty ]]; then
        printf "Install them now? [y/N] "
        read -r answer 2>/dev/null </dev/tty || echo
    fi
    case "$answer" in
        [Yy]*) ;;
        *) echo "⛔ Nothing installed."; exit 0 ;;
    esac
fi

if command -v apt-get >/dev/null; then
    sudo apt-get update
fi
"${INSTALL[@]}" "${PACKAGES[@]}"
echo "✅ Dependencies installed."
