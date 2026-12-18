#!/usr/bin/env bash
# Host-side Cloudflare quick tunnel for the dumper control server on port 8080.
set -euo pipefail

PORT="${1:-8080}"
CLOUDFLARED="${HOME}/.local/bin/cloudflared"

if ! command -v cloudflared >/dev/null 2>&1; then
    if [[ ! -x "${CLOUDFLARED}" ]]; then
        echo "cloudflared not found. Installing to ~/.local/bin..." >&2
        mkdir -p "${HOME}/.local/bin"
        case "$(uname -m)" in
            x86_64|amd64) asset="cloudflared-linux-amd64" ;;
            aarch64|arm64) asset="cloudflared-linux-arm64" ;;
            *) echo "Unsupported host architecture: $(uname -m)" >&2; exit 1 ;;
        esac
        curl -fsSL "https://github.com/cloudflare/cloudflared/releases/latest/download/${asset}" \
            -o "${CLOUDFLARED}"
        chmod +x "${CLOUDFLARED}"
    fi
    PATH="${HOME}/.local/bin:${PATH}"
fi

if ! (exec 3<>"/dev/tcp/127.0.0.1/${PORT}") 2>/dev/null; then
    echo "Nothing is listening on port ${PORT}." >&2
    echo "Start ./run_rosemary_dumper.sh first and wait for 'Control server started'." >&2
    exit 1
fi

echo "Port ${PORT} is up. Starting tunnel..."
echo "Paste the public https://*.trycloudflare.com URL into the in-game Control Server URL box."
exec cloudflared tunnel --url "http://127.0.0.1:${PORT}"
