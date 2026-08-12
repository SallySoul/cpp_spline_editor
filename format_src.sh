find src include '(' \
  -name '*.c' \
  -or -name '*.cpp' \
  -or -name '*.h' \
  -or -name '*.hpp' \
')' -exec \
clang-format -i --style=file --verbose {} ';'
