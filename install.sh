#!/usr/bin/env bash
# Builds and installs sbtty from the latest sources.
# Usage: curl -fsSL https://raw.githubusercontent.com/VivicatcHub/SoundBoardTTY/main/install.sh | bash
set -euo pipefail

REPO_URL="https://github.com/VivicatcHub/SoundBoardTTY.git"
PREFIX="${PREFIX:-/usr/local}"

command -v git >/dev/null || { echo "❌ git is required." >&2; exit 1; }

TMP_DIR="$(mktemp -d)"
trap 'rm -rf "$TMP_DIR"' EXIT

echo "⬇️  Downloading SoundBoardTTY..."
git clone --quiet --depth 1 "$REPO_URL" "$TMP_DIR/SoundBoardTTY"
cd "$TMP_DIR/SoundBoardTTY"

./dependencies.sh
echo "🔨 Building..."
make
echo "📥 Installing to $PREFIX/bin (needs sudo)..."
sudo make install PREFIX="$PREFIX"
echo "✅ Done! Run 'sbtty' to start."
