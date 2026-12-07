#!/usr/bin/env bash
# ============================================================
# 单文件一键编译并运行（像 Python 那样一条命令搞定）
# 用法:
#   ./run.sh 01_basics/01_hello.cpp
#   ./run.sh 08_inherit/02_virtual.cpp
#   ./run.sh 01_hello.cpp          # 也可以只写文件名，自动在全目录里找
#   ./run.sh 01_hello.cpp -- 1 2   # -- 后面的参数会传给程序
# ============================================================
set -u
cd "$(dirname "$0")" || exit 1

if [ $# -lt 1 ]; then
  echo "用法: ./run.sh <源文件路径> [-- 程序参数...]"
  echo "例如: ./run.sh 01_basics/01_hello.cpp"
  echo "      ./run.sh 19_projects/02_matrix/main.cpp   # 多文件工程不能单编，见 README"
  exit 1
fi

SRC="$1"; shift
ARGS=()
[ "${1:-}" = "--" ] && shift && ARGS=("$@")

# 只给文件名时，自动搜索唯一匹配
if [ ! -f "$SRC" ]; then
  HIT=$(find . -name "$SRC" -not -path "./.bin/*" -not -path "*/build/*" | head -5)
  CNT=$(echo "$HIT" | grep -c . )
  if [ "$CNT" -eq 0 ]; then echo "❌ 找不到文件: $SRC"; exit 1; fi
  if [ "$CNT" -gt 1 ]; then echo "⚠ 匹配到多个同名文件，请写全路径:"; echo "$HIT"; exit 1; fi
  SRC="$HIT"
fi

# 多文件工程里只给了某个 .cpp，会链接失败，提前提醒
case "$SRC" in
  *17_engineering/02_multifile/*|*19_projects/01_student_manager/*|*19_projects/02_matrix/*)
    echo "⚠ $SRC 属于多文件工程，需要一起编译。请用："
    d=$(dirname "$SRC")
    while [ ! -f "$d/CMakeLists.txt" ] && [ "$d" != "." ]; do d=$(dirname "$d"); done
    target=$(grep -m1 'add_executable' "$d/CMakeLists.txt" | sed 's/.*add_executable([[:space:]]*\([A-Za-z0-9_]*\).*/\1/')
    echo "  cd $d && cmake -S . -B build && cmake --build build -j && ./build/$target"
    exit 1
    ;;
esac

mkdir -p /tmp/cpprun
OUT="/tmp/cpprun/$(basename "${SRC%.cpp}")"

echo "🔨 编译 $SRC"
if ! g++ -std=c++20 -g -O0 -Wall -Wextra -pthread "$SRC" -o "$OUT"; then
  echo "❌ 编译失败，看上面报错（编译器说的位置通常就是问题所在）"
  exit 1
fi

echo "▶ 运行 $OUT"
echo "----------------------------------------"
"$OUT" "${ARGS[@]}"
rc=$?
echo "----------------------------------------"
echo "退出码: $rc"
exit $rc