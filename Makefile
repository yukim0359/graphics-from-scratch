SHELL := /bin/bash

.PHONY: build format convert

build:
	cmake --build build -j

convert:
	shopt -s nullglob
	for ppm in out/*.ppm; do \
	  convert "$$ppm" "$${ppm%.ppm}.png"; \
	done

format:
	find . -type f \
	  \( -name '*.hpp' -o -name '*.cuh' -o -name '*.cpp' -o -name '*.cu' \) \
	  -not -path './build/*' \
	  -print0 | xargs -0 clang-format -i
