#!/usr/bin/env bash
# ============================================================
# 一键编译并运行全部单文件案例
# 用法:
#   bash build_all.sh                       # 编译+运行全部
#   bash build_all.sh 07                    # 只跑第 07 章
#   bash build_all.sh 07_class              # 同上，章节目录名也行
#   bash build_all.sh 07_class/01_class_basics.cpp   # 只跑这一个文件
#   bash build_all.sh 07 -r                 # 只编译不运行
# 想跑单文件更推荐: ./run.sh 07_class/01_class_basics.cpp
# ============================================================
set -u
cd "$(dirname "$0")" || exit 1

FILTER="${1:-}"
RUN_IT=1
[ "${2:-}" = "-r" ] && RUN_IT=0

STD="-std=c++20"
FLAGS="-O1 -Wall -Wextra -g -pthread"
OUT=".bin"
mkdir -p "$OUT"

# 多文件工程单独用 CMake 编译，这里跳过
SKIP_DIRS="17_engineering/00_header_source_split 17_engineering/02_multifile 19_projects/01_student_manager 19_projects/02_matrix"

pass=0; fail=0; failed_list=""; BUILT=""

# ---- 筛选规则（很重要，避免"只想看 01 却跑了一大堆"）----
# 1) 传的是 .cpp 文件路径         → 只编这一个
# 2) 传的是章节目录名（01 / 01_basics / 07_class）→ 只编这一章
# 3) 传的是任意关键字             → 路径包含它的都编（宽松模式）
MODE="all"
if [ -n "$FILTER" ]; then
  if [ -f "$FILTER" ]; then
    MODE="file"
  elif [ -d "$FILTER" ]; then
    MODE="dir"
  elif ls -d "${FILTER}"* 2>/dev/null | grep -q '^'"${FILTER}"; then
    MODE="dir"
  else
    MODE="grep"
  fi
fi

echo "筛选模式: $MODE ${FILTER:+（关键词/路径: $FILTER）}"
echo

while IFS= read -r f; do
  rel="${f#./}"

  # ---- 按模式过滤 ----
  case "$MODE" in
    file)
      # 允许写 ./01_basics/x.cpp 或 01_basics/x.cpp
      [ "$rel" = "${FILTER#./}" ] || continue
      ;;
    dir)
      # 只匹配以该章节名开头的顶层目录，不会误伤其它章里的 01_xxx.cpp
      top="${rel%%/*}"
      case "$top" in "$FILTER"*) ;; *) continue ;; esac
      ;;
    grep)
      case "$f" in *"$FILTER"*) ;; *) continue ;; esac
      ;;
  esac

  skip=0
  for d in $SKIP_DIRS; do
    case "$rel" in "$d"/*) skip=1 ;; esac
  done
  [ $skip -eq 1 ] && continue

  name=$(echo "$rel" | sed 's#/#_#g; s#\.cpp$##')
  if g++ $STD $FLAGS "$f" -o "$OUT/$name" 2> "$OUT/$name.err"; then
    pass=$((pass+1))
    rm -f "$OUT/$name.err"
    BUILT="$BUILT $OUT/$name"
    echo "✅ 编译通过  $f"
  else
    fail=$((fail+1))
    failed_list="$failed_list\n  $f"
    echo "❌ 编译失败  $f"
    sed -n '1,8p' "$OUT/$name.err" | sed 's/^/     /'
  fi
done < <(find . -name "*.cpp" -not -path "./.bin/*" -not -path "*/build/*" | sort)

echo
echo "================ 单文件汇总 ================"
echo "编译通过: $pass 个    失败: $fail 个"
if [ $fail -gt 0 ]; then
  echo -e "失败清单:$failed_list"
  echo "（先修完编译错误，再看下面的运行结果）"
fi

# ---------- 多文件工程：CMake ----------
echo
echo "================ 多文件工程（CMake）================"
CMAKE_PROJECTS="17_engineering/00_header_source_split 17_engineering/02_multifile 19_projects/02_matrix"
for proj in $CMAKE_PROJECTS; do
  [ -n "$FILTER" ] && case "$proj" in *"$FILTER"*) ;; *) continue ;; esac
  echo "--- $proj"
  if cmake -S "$proj" -B "$proj/build" -DCMAKE_BUILD_TYPE=Debug > /dev/null 2>&1 \
     && cmake --build "$proj/build" -j > /tmp/cmake_build.log 2>&1; then
    echo "    ✅ 构建成功"
  else
    echo "    ❌ 构建失败，日志末尾："
    tail -15 /tmp/cmake_build.log | sed 's/^/       /'
  fi
done
# 学生管理系统是交互式程序，不在这里自动跑，只编译
if [ -z "$FILTER" ] || [[ "19_projects/01_student_manager" == *"$FILTER"* ]]; then
  proj="19_projects/01_student_manager"
  echo "--- $proj（交互式，仅编译）"
  if cmake -S "$proj" -B "$proj/build" -DCMAKE_BUILD_TYPE=Debug > /dev/null 2>&1 \
     && cmake --build "$proj/build" -j > /tmp/cmake_build2.log 2>&1; then
    echo "    ✅ 构建成功，手动运行：./$proj/build/student_manager"
  else
    echo "    ❌ 构建失败，日志末尾："
    tail -15 /tmp/cmake_build2.log | sed 's/^/       /'
  fi
fi

if [ $RUN_IT -eq 0 ]; then
  echo
  echo "已指定 -r：跳过运行。"
  exit 0
fi

echo
echo "================ 运行全部已编译程序（各 3 秒超时）================"
for exe in $BUILT; do
  [ -x "$exe" ] || continue
  echo
  echo "▶▶▶ $(basename "$exe")"
  timeout 3 "$exe" < /dev/null 2>&1 | head -20
  [ ${PIPESTATUS[0]} -eq 124 ] && echo "    (超时结束：并发/循环类案例属正常)"
done

echo
echo "================ 完成 ================"
echo "单文件案例：直接 g++ 即可，产物在 .bin/"
echo "多文件工程：cd 到目录后 cmake -S . -B build && cmake --build build"
echo "VS Code 调试：打开任意 .cpp 按 F5（配置见 .vscode/README.md）"
