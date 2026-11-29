#!/bin/sh
# The scenarios on the Linux console: the trace of test/<name>.in compared
# with test/<name>.txt (HSMC_BUILD: the build command, hsmc-build by default)
set -e
cd "$(dirname "$0")/.."
${HSMC_BUILD:-hsmc-build} --platform LinuxConsole --out build/LinuxConsole/hsm-box \
    diagrams/hsm-box.graphml
for scenario in test/*.in; do
    name=$(basename "$scenario" .in)
    build/LinuxConsole/hsm-box/hsm-box < "$scenario" | diff -u "test/$name.txt" -
    echo "ok   the $name scenario"
done
