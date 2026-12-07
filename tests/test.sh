
#!/bin/bash

set -e

echo "Running minigrep tests..."

run_test() {
    local description="$1"
    local expected="$2"
    local actual="$3"

    if [[ "$actual" == "$expected" ]]; then
        echo "PASS: $description"
    else
        echo "FAIL: $description"
        echo "Expected: $expected"
        echo "Actual:   $actual"
        exit 1
    fi
}

# Test 1: Basic searching
expected='Say hello to the world.
hello again!'

actual=$(./minigrep hello tests/sample.txt)

run_test "Basic searching" "$expected" "$actual"
