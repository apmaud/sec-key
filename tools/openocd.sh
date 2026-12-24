#!/bin/bash
# tools/openocd.sh : connect OpenOCD to the stick through the Debug Probe.
# On its own it waits for GDB (port 3333); flash.sh adds the commands that load a program.
OCD=$HOME/pico/openocd
exec "$OCD/openocd" -s "$OCD/scripts" -f interface/cmsis-dap.cfg -f target/rp2350.cfg \
    -c "adapter speed 5000" "$@"
