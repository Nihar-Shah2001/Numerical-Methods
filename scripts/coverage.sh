#!/usr/bin/env bash
# Runs the tests with coverage, and fails if any line of the library is not covered.
# Needs the tools in scripts/requirements-lint.txt.
set -euo pipefail
cd "$(dirname "$0")/.."

cmake --preset coverage >/dev/null
cmake --build --preset coverage >/dev/null
find build-coverage -name '*.gcda' -delete
ctest --preset coverage
# Compilers disagree on whether a lone closing brace is ever run, so those lines do not count.
args=(--root . --filter src/ --exclude-lines-by-pattern '^\s*}\s*$' --print-summary --txt --fail-under-line 100)
if [[ "$(uname)" == "Darwin" ]]; then
  args+=(--gcov-executable "xcrun llvm-cov gcov")
fi
gcovr "${args[@]}" build-coverage
