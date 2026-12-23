# Compilers & runtimes (override on command line if desired)
ifeq ($(origin CXX),default)
CXX       := $(if $(wildcard /opt/homebrew/bin/g++-16),/opt/homebrew/bin/g++-16,g++)
endif
CXXFLAGS  ?= -std=c++20 -O2 -Wall -Wextra -Wshadow -fsanitize=address,undefined -Icpp/include

JAVA_HOME ?= /opt/homebrew/opt/openjdk@21
JAVAC     := $(if $(wildcard $(JAVA_HOME)/bin/javac),$(JAVA_HOME)/bin/javac,javac)
JAVA      := $(if $(wildcard $(JAVA_HOME)/bin/java),$(JAVA_HOME)/bin/java,java)

PYTHON    ?= python3
PYTEST    ?= pytest

BUILD_DIR := build

.PHONY: help new cpp java py test test-cpp test-java test-py clean

help:
	@echo "LeetCode Practice Commands:"
	@echo "  make new ID=1 NAME='Two Sum' [LANG=all|cpp|java|py]"
	@echo "  make cpp FILE=cpp/problems/0001_two_sum.cpp"
	@echo "  make java FILE=java/problems/P0001TwoSum.java"
	@echo "  make py FILE=python/problems/test_0001_two_sum.py"
	@echo "  make test         Run all C++, Java, and Python problem tests"
	@echo "  make test-cpp     Compile and run all C++ problems"
	@echo "  make test-java    Compile and run all Java problems"
	@echo "  make test-py      Run pytest on all Python problems"
	@echo "  make clean        Remove build/ and Python caches"

NEW_LANG := $(if $(filter command line,$(origin LANG)),$(LANG),all)

new:
	@test -n "$(ID)" && test -n "$(NAME)" || (echo "Usage: make new ID=1 NAME='Two Sum' [LANG=all|cpp|java|py]" && exit 1)
	@$(PYTHON) scripts/new.py --id "$(ID)" --name "$(NAME)" --lang "$(NEW_LANG)"

cpp:
	@test -n "$(FILE)" || (echo "Usage: make cpp FILE=cpp/problems/0001_two_sum.cpp" && exit 1)
	@mkdir -p $(BUILD_DIR)/cpp
	@out="$(BUILD_DIR)/cpp/$$(basename "$(FILE)" .cpp)"; \
		echo "-> [C++] $(FILE)"; \
		$(CXX) $(CXXFLAGS) "$(FILE)" -o "$$out" && "$$out"

java:
	@test -n "$(FILE)" || (echo "Usage: make java FILE=java/problems/P0001TwoSum.java" && exit 1)
	@cls="$$(basename "$(FILE)" .java)"; \
		outdir="$(BUILD_DIR)/java/$$cls"; \
		rm -rf "$$outdir" && mkdir -p "$$outdir"; \
		echo "-> [Java] $(FILE)"; \
		$(JAVAC) -d "$$outdir" java/lib/*.java "$(FILE)" && $(JAVA) -ea -cp "$$outdir" "$$cls"

py:
	@test -n "$(FILE)" || (echo "Usage: make py FILE=python/problems/test_0001_two_sum.py" && exit 1)
	@echo "-> [Python] $(FILE)"
	@PYTHONPATH=python $(PYTEST) -v "$(FILE)"

test-cpp:
	@set -e; for f in cpp/problems/*.cpp; do \
		$(MAKE) --no-print-directory cpp FILE="$$f"; \
	done

test-java:
	@set -e; for f in java/problems/*.java; do \
		$(MAKE) --no-print-directory java FILE="$$f"; \
	done

test-py:
	@echo "-> [Python] pytest"
	@cd python && $(PYTEST)

test: test-cpp test-java test-py

clean:
	@rm -rf $(BUILD_DIR) .pytest_cache python/.pytest_cache
	@find . -type d -name __pycache__ -exec rm -rf {} +
