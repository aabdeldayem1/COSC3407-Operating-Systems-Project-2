#!/usr/bin/env bash
# Recreates the full Task 1, Task 2, and Task 3 tests output.
# Can be placed in and run from either the repository root or proj2/.

set -u

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [ -d "$SCRIPT_DIR/proj2" ] && [ -f "$SCRIPT_DIR/bin/nachos" ]; then
    PROJ2_DIR="$SCRIPT_DIR/proj2"
elif [ -f "$SCRIPT_DIR/nachos.conf" ] && [ -f "$SCRIPT_DIR/../bin/nachos" ]; then
    PROJ2_DIR="$SCRIPT_DIR"
else
    echo "Error: Could not locate proj2/ and bin/nachos." >&2
    echo "Place this script in the repository root or the proj2/ directory and re-run." >&2
    exit 1
fi

# On macOS set Java 8 manually if installed (required for Nachos SecurityManager)
if [ "$(uname -s)" = "Darwin" ] && [ -x /usr/libexec/java_home ]; then
    JAVA8_HOME="$(/usr/libexec/java_home -v 1.8 2>/dev/null || true)"
    if [ -n "$JAVA8_HOME" ]; then
        export JAVA_HOME="$JAVA8_HOME"
        export PATH="$JAVA_HOME/bin:$PATH"
    fi
fi

# Prevents reflection inflation SecurityException during interative process tests
export JAVA_TOOL_OPTIONS="-Dsun.reflect.inflationThreshold=1000000"

cd "$PROJ2_DIR" || exit 1

# check Java sources are compiled
if command -v gmake >/dev/null 2>&1; then
    gmake >/dev/null
elif command -v make >/dev/null 2>&1; then
    make >/dev/null
fi

LOG_FILE="$SCRIPT_DIR/test_results.txt"

run_suite() {
    echo "=== TASK 1: File Syscalls ==="
    echo q | ../bin/nachos -x testFile.coff

    echo "=== TASK 1: Console I/O ==="
    printf "qhello\n" | ../bin/nachos -x task1_console.coff

    echo "=== TASK 1: Root Halt ==="
    echo q | ../bin/nachos -x halt.coff

    echo "=== TASK 1: Child Halt ==="
    echo q | ../bin/nachos -x task1_halt_parent.coff

    echo "=== TASK 2: VM & Multiprogramming ==="
    echo q | ../bin/nachos -x task2_testFile.coff

    echo "=== TASK 3: Exec, Join, Exit (1-11) ==="
    echo q | ../bin/nachos -x task3_testFile.coff

    echo "=== TASK 3: Last Process Exits (12) ==="
    echo q | ../bin/nachos -x task3_last_exit.coff
}

run_suite 2>&1 | tee "$LOG_FILE"

echo ""
echo "Full test output saved to: $LOG_FILE"
