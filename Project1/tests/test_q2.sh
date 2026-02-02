#!/bin/bash

echo "=============================="
echo "Running APP2 Security Analyzer Tests"
echo "=============================="
echo

echo "=============================="
echo "[1] Testing vulnerable1.c"
echo "Expected: -s and -r should report issues"
echo "=============================="
./app2 -s tests/samples/vulnerable1.c
echo
./app2 -r tests/samples/vulnerable1.c
echo
./app2 -x tests/samples/vulnerable1.c
echo

echo "=============================="
echo "[2] Testing vulnerable2.c"
echo "Expected: -x should report issues"
echo "=============================="
./app2 -s tests/samples/vulnerable2.c
echo
./app2 -r tests/samples/vulnerable2.c
echo
./app2 -x tests/samples/vulnerable2.c
echo

echo "=============================="
echo "[3] Testing safe_example.c"
echo "Expected: No warnings"
echo "=============================="
./app2 -s tests/samples/safe_example.c
echo
./app2 -r tests/samples/safe_example.c
echo
./app2 -x tests/samples/safe_example.c
echo

echo "=============================="
echo "All APP2 tests completed"
echo "=============================="
