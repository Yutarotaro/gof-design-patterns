#!/bin/sh
# 全サンプルを実行して、落ちるものがないか確認する。
set -u
cd "$(dirname "$0")"

PYTHON=${PYTHON:-python3}
CXX=${CXX:-c++}
BIN=cpp/bin
mkdir -p "$BIN"

fail=0

echo "== Python (${PYTHON}) =="
for f in python/*.py; do
    if "$PYTHON" "$f" >/dev/null 2>&1; then
        echo "  ok   $f"
    else
        echo "  FAIL $f"
        "$PYTHON" "$f" 2>&1 | tail -3 | sed 's/^/       /'
        fail=$((fail + 1))
    fi
done

echo "== C++ (${CXX} -std=c++17) =="
for f in cpp/*.cpp; do
    exe="$BIN/$(basename "$f" .cpp)"
    if ! "$CXX" -std=c++17 -o "$exe" "$f" 2>/dev/null; then
        echo "  FAIL $f (compile)"
        "$CXX" -std=c++17 -o "$exe" "$f" 2>&1 | head -5 | sed 's/^/       /'
        fail=$((fail + 1))
        continue
    fi
    if "$exe" >/dev/null 2>&1; then
        echo "  ok   $f"
    else
        echo "  FAIL $f (run)"
        fail=$((fail + 1))
    fi
done

echo
if [ "$fail" -eq 0 ]; then
    echo "全て成功"
else
    echo "失敗: ${fail} 件"
fi
exit "$fail"
