#!/usr/bin/env bash
# Refresh disc1/ and disc2/ from the working decompdecomp projects.
# The snapshots are copies, so run this before committing new work.
# Override the location of the working projects with SRC_ROOT=/path/to/workspace.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"
SRC_ROOT="${SRC_ROOT:-$(dirname "$ROOT")}"

sync_one() {
  local from="$1" to="$2"
  if [ ! -d "$from" ]; then
    echo "missing source project: $from" >&2
    exit 1
  fi
  mkdir -p "$to"
  if command -v rsync >/dev/null 2>&1; then
    rsync -a --delete "$from/" "$to/"
  else
    find "$to" -mindepth 1 -delete
    cp -a "$from/." "$to/"
  fi
}

sync_one "$SRC_ROOT/resident-evil-2-dual-shock-ver-usa-disc-/progress" "$ROOT/disc1"
sync_one "$SRC_ROOT/resident-evil-2-dual-shock-ver-usa-disc--2/progress" "$ROOT/disc2"

echo "synced. review with: git -C \"$ROOT\" status"
