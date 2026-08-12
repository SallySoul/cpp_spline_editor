git status \
 | rg '\W+(modified|new file):\W+([a-zA-Z./]+)' -r '$2' \
 | rg '\.(cpp|h|hpp)$' \
 | xargs -n 1 realpath \
 | xargs clang-format -i --style=file --verbose
