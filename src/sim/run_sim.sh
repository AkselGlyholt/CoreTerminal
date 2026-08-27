#!/usr/bin/env bash
# Launched by the CLion "sim" run configuration. Rebuilds first so Run
# always reflects the current source, then execs the binary so it replaces
# this shell (signals/window-close behave like running the binary directly).
# No `set -e`: a compile error should print pio's own diagnostics and stop
# here with a clear message, not silently skip straight past `exec` to a
# terminal that just looks empty.
cd "$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
if ! pio run -e sim; then
    echo "sim build failed - not launching" >&2
    exit 1
fi
exec .pio/build/sim/program
