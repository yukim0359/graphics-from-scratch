SHELL := /bin/bash

.PHONY: build format

build:
	cmake --build build -j

format:
	find . -type f \
	  \( -name '*.hpp' -o -name '*.cuh' -o -name '*.cpp' -o -name '*.cu' \) \
	  -not -path './build/*' \
	  -print0 | xargs -0 clang-format -i
