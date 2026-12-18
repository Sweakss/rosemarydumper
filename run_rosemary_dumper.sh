#!/usr/bin/env bash
# Run the macOS Roblox dumper as a guest inside Rosemary on Linux.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BINARY="${ROOT}/out/macos-release/roblox-dumper"

if [[ ! -x "${BINARY}" ]]; then
    echo "Dumper binary not found: ${BINARY}" >&2
    echo "Build it first with the cross toolchain (see README_ROSEMARY.md)." >&2
    exit 1
fi

ROSEMARY_BIN="${ROSEMARY_BIN:-}"
if [[ -z "${ROSEMARY_BIN}" ]]; then
    if command -v rosemary >/dev/null 2>&1; then
        ROSEMARY_BIN="$(command -v rosemary)"
    elif [[ -x "${HOME}/rosemary/target/release/rosemary" ]]; then
        ROSEMARY_BIN="${HOME}/rosemary/target/release/rosemary"
    else
        echo "rosemary not found; set ROSEMARY_BIN=/path/to/rosemary" >&2
        exit 1
    fi
fi

if ! pgrep -f 'rosemary.*Roblox.app' >/dev/null 2>&1; then
    cat >&2 <<'WARN'
Warning: I do not see Roblox running under Rosemary.
Start Roblox first, or start this dumper and then launch Roblox within 120 seconds.
The dumper needs the RobloxPlayer guest process before it can listen on port 8080.
WARN
fi

echo "Starting macOS dumper inside Rosemary..."
echo "Port 8080 is exposed on the host so a Linux cloudflared instance can tunnel to it."
echo

exec "${ROSEMARY_BIN}" "${BINARY}"
