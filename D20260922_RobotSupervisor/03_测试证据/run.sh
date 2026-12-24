#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
evidence=03_测试证据
build=$(mktemp -d)
trap 'rm -rf "$build"' EXIT
if [[ ${1:-} == record ]]; then
  sha256sum 02_我的提交/replay.cpp "$evidence"/{run.sh,control.in,fault.in} > "$build/SHA256SUMS"
else
  sha256sum -c "$evidence/SHA256SUMS"
fi

run() {
  local label=$1 status=0
  shift
  "$@" || status=$?
  echo "$label exit=$status" >> "$build/results.txt"
  return "$status"
}

g++ --version > "$build/results.txt"
run compile g++ -std=c++17 -Wall -Wextra -Wpedantic 02_我的提交/replay.cpp -o "$build/replay"
for group in control fault; do
  run "$group" "$build/replay" < "$evidence/$group.in" > "$build/$group.stdout"
  if [[ ${1:-} != record ]]; then
    cmp "$build/$group.stdout" "$evidence/$group.stdout"
  fi
done
cat "$build/results.txt"
if [[ ${1:-} == record ]]; then
  cp "$build"/{control.stdout,fault.stdout,results.txt,SHA256SUMS} "$evidence/"
fi
