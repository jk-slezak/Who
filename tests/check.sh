#!/bin/sh
set -eu

UNKNOWN_USER=no-such-user-for-who-tests

fail() {
  echo "FAIL: $*" >&2
  exit 1
}

expect_exit() {
  expected=$1
  shift
  set +e
  "$@" > /dev/null 2>&1
  actual=$?
  set -e
  [ "$actual" -eq "$expected" ] || fail "'$*' exited with $actual, expected $expected"
}

for binary in ./who ./who-sanitized; do
  expect_exit 0 "$binary"
  expect_exit 0 "$binary" -h -g
  expect_exit 1 "$binary" -x
  expect_exit 1 "$binary" unexpected-argument
done

groups_from_growing_buffer=$(./groups-test-growing-buffer)
groups_from_large_buffer=$(./groups-test-large-buffer)
[ -n "$groups_from_large_buffer" ] || fail "no groups listed for $(id -un)"
[ "$groups_from_growing_buffer" = "$groups_from_large_buffer" ] ||
  fail "growing buffer listed '$groups_from_growing_buffer', large buffer listed '$groups_from_large_buffer'"

unknown_user_stderr=$(./groups-test-large-buffer "$UNKNOWN_USER" 2>&1 > /dev/null)
[ "$unknown_user_stderr" = "who: no passwd entry for $UNKNOWN_USER" ] ||
  fail "unexpected stderr for unknown user: '$unknown_user_stderr'"

echo "All checks passed."
