#!/bin/sh
# The game scenario on the Linux console: the trace compared with test/game.txt
# (HSMC_BUILD: the build command, hsmc-build by default)
set -e
cd "$(dirname "$0")/.."
${HSMC_BUILD:-hsmc-build} --platform LinuxConsole --out build/LinuxConsole/hsm-box \
    diagrams/hsm-box.graphml --run < test/game.in | diff -u test/game.txt -
echo "ok   the game scenario"
