#!/bin/bash
# tools/flash.sh NAME : load firmware/build/NAME.elf into the stick and start it
here="$(cd "$(dirname "$0")" && pwd)"
elf="$here/../firmware/build/${1:-seckey}.elf"
[ -f "$elf" ] || { echo "no such program: $elf"; exit 1; }
if pgrep -x openocd > /dev/null; then
    echo "OpenOCD is already running in another window. Press Ctrl-C there first."; exit 1
fi
exec "$here/openocd.sh" -c "program $elf verify reset exit"
