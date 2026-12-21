
#!/usr/bin/env bash

set -u

COMPILER="${1:-build/mayuc}"

if [[ ! -x "$COMPILER" ]]; then
    printf "ERROR: Compiler not found or not executable: %s\n" "$COMPILER" >&2
    exit 1
fi

passed=0
failed=0

run_case() {
    local name="$1"
    local source_file="$2"
    local expected_exit_code="$3"
    local expected_message="$4"

    local output
    local actual_exit_code

    if [[ ! -f "$source_file" ]]; then
        printf "FAIL: %s (source file not found)\n" "$name"
        ((failed += 1))
        return
    fi

    if output=$("$COMPILER" "$source_file" 2>&1); then
        actual_exit_code=0
    else
        actual_exit_code=$?
    fi

    if [[ "$actual_exit_code" -eq "$expected_exit_code" ]] &&
       [[ "$output" == *"$expected_message"* ]]; then
        printf "PASS: %s\n" "$name"
        ((passed += 1))
    else
        printf "FAIL: %s\n" "$name"
        printf "  Expected exit code: %s\n" "$expected_exit_code"
        printf "  Actual exit code:   %s\n" "$actual_exit_code"
        printf "  Expected message:   %s\n" "$expected_message"
        printf "  Actual output:\n%s\n" "$output"
        ((failed += 1))
    fi
}

run_case "valid expression" \
    "tests/programs/valid_expression.mayu" \
    0 "Result: 7"

run_case "syntax error" \
    "tests/programs/syntax_error.mayu" \
    1 "Syntax error at line 1, column 5"

run_case "integer out of range" \
    "tests/programs/integer_out_of_range.mayu" \
    1 "outside the int32 range"

run_case "division by zero" \
    "tests/programs/division_by_zero.mayu" \
    1 "Division by zero"

run_case "arithmetic overflow" \
    "tests/programs/arithmetic_overflow.mayu" \
    1 "Arithmetic overflow"

printf "\nIntegration tests: %d passed, %d failed\n" "$passed" "$failed"

if [[ "$failed" -ne 0 ]]; then
    exit 1
fi

exit 0