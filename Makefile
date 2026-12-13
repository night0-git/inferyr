CLANG_FORMAT ?= clang-format
FORMAT_DIRS := include src tools tests

.PHONY: format

format:
	find $(FORMAT_DIRS) -type f \( -name '*.h' -o -name '*.hpp' -o -name '*.cpp' -o -name '*.cc' -o -name '*.cxx' \) -exec $(CLANG_FORMAT) -i {} +
