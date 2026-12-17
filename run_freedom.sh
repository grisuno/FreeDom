#!/usr/bin/env bash
# Thin wrapper over the Makefile (single source of truth). In a Wayland session the
# browser runs directly; in an X11 session (KDE/X11, ...) it runs inside a nested weston.
# Usage: ./run_freedom.sh [url]
set -euo pipefail
URL="${1:-}"
if [ -n "${WAYLAND_DISPLAY:-}" ]; then
  exec make run URL="$URL"
fi
exec make run-x11 URL="$URL"
