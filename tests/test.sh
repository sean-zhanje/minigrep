#!/bin/bash

passed=0
total=0

echo "Running minigrep tests..."
echo ""

run_test() {
    local description="$1"
    local expected="$2"
    local actual="$3"

    total=$((total + 1))

    if [[ "$actual" == "$expected" ]]; then
        echo "✓ $description"
        passed=$((passed + 1))
    else
        echo "✗ $description"
        echo "    Expected: $expected"
        echo "    Actual:   $actual"
    fi
}

# Test 1: Basic searching
expected='Say hello to the world.
hello again!'

actual=$(./minigrep hello tests/sample.txt)

run_test "Basic searching" "$expected" "$actual"

# Test 2: Line numbers
expected='3: Say hello to the world.
5: hello again!'

actual=$(./minigrep -n hello tests/sample.txt)

run_test "Line numbers" "$expected" "$actual"

# Test 3: Count matches
expected='2'

actual=$(./minigrep -c hello tests/sample.txt)

run_test "Count matches" "$expected" "$actual"

# Test 4: List filename
expected='tests/sample.txt'

actual=$(./minigrep -l hello tests/sample.txt)

run_test "List filename" "$expected" "$actual"

# Test 5: Quiet mode (match found)
actual=$(./minigrep -q hello tests/sample.txt)

run_test "Quiet mode output" "" "$actual"

# Test 6: Quiet mode returns 0 when a match is found
if ./minigrep -q hello tests/sample.txt; then
    status='success'
else
    status='failure'
fi

run_test "Quiet mode exit status (match found)" "success" "$status"

# Test 7: Quiet mode returns 1 when no match is found
if ./minigrep -q nonexistent tests/sample.txt; then
    status='failure'
else
    status='success'
fi

run_test "Quiet mode exit status (no match)" "success" "$status"

# Test 8: No matches
expected=''
actual=$(./minigrep nonexistent tests/sample.txt)

run_test "No matches" "$expected" "$actual"

# Test 9: Empty query
if ./minigrep "" tests/sample.txt 2>/dev/null; then
    status='failure'
else
    status='success'
fi

run_test "Empty query" "success" "$status"

# Test 10: Missing file
if ./minigrep hello tests/nonexistent.txt 2>/dev/null; then
    status='failure'
else
    status='success'
fi

run_test "Missing file" "success" "$status"

# Test 11: File without trailing newline
expected='hello without newline'
actual=$(./minigrep hello tests/no_newline.txt)

run_test "Missing trailing newline" "$expected" "$actual"

# Test 12: Combined flags (-nc)
expected='2'
actual=$(./minigrep -nc hello tests/sample.txt)

run_test "Combined flags" "$expected" "$actual"

# Test 13: List filename takes priority over count
expected='tests/sample.txt'
actual=$(./minigrep -lc hello tests/sample.txt)

run_test "Flag precedence (-lc)" "$expected" "$actual"

# Test 14: Quiet mode takes priority over other flags
expected=''
actual=$(./minigrep -nclq hello tests/sample.txt)

run_test "Flag precedence (-nclq)" "$expected" "$actual"

# Test 15: Case-insensitive search (uppercase query)
expected='Hello there!
Say hello to the world.
hello again!'

actual=$(./minigrep -i HELLO tests/sample.txt)

run_test "Case-insensitive search (uppercase)" "$expected" "$actual"

# Test 16: Case-insensitive search (mixed-case query)
actual=$(./minigrep -i HeLLo tests/sample.txt)

run_test "Case-insensitive search (mixed case)" "$expected" "$actual"

# Test 17: Case-insensitive search (no match)
expected=''
actual=$(./minigrep -i nonexistent tests/sample.txt)

run_test "Case-insensitive search (no match)" "$expected" "$actual"

# Test 18: Invert match
expected=$(grep -v hello tests/sample.txt)
actual=$(./minigrep -v hello tests/sample.txt)

run_test "Invert match" "$expected" "$actual"

# Test 19: Invert count
expected=$(grep -vc hello tests/sample.txt)
actual=$(./minigrep -vc hello tests/sample.txt)

run_test "Invert count" "$expected" "$actual"

# Test 20: Invert match with line numbers
expected=$'1: Hello there!
2: This is a C programming project.
4: Nothing interesting here.'
actual=$(./minigrep -vn hello tests/sample.txt)

run_test "Invert match with line numbers" "$expected" "$actual"

# Test 21: Invert + ignore case
expected=$(grep -vi hello tests/sample.txt)
actual=$(./minigrep -vi HELLO tests/sample.txt)

run_test "Invert with ignore case" "$expected" "$actual"

# Test 22: Whole word match
expected=$(grep -w hello tests/sample.txt)
actual=$(./minigrep -w hello tests/sample.txt)

run_test "Whole word match" "$expected" "$actual"

# Test 23: Whole word count
expected=$(grep -wc hello tests/sample.txt)
actual=$(./minigrep -wc hello tests/sample.txt)

run_test "Whole word count" "$expected" "$actual"

# Test 24: Whole word + ignore case
expected=$(grep -wi hello tests/sample.txt)
actual=$(./minigrep -wi HELLO tests/sample.txt)

run_test "Whole word with ignore case" "$expected" "$actual"

echo ""
echo "Passed $passed/$total tests"

# non-zero exit if anything failed
[[ "$passed" -eq "$total" ]]