# Interview Prep (LeetCode)

Ready-to-use multi-language LeetCode workspace for **C++20**, **Java 21**, and **Python 3.14**.

## Toolchain

| Language | Compiler / Runtime | Notes |
| --- | --- | --- |
| C++ | `/opt/homebrew/bin/g++-16` (`-std=c++20`) | ASan + UBSan enabled by default, `<bits/stdc++.h>` & `leetcode.hpp` available |
| Java | `/opt/homebrew/opt/openjdk@21` (Java 21 LTS) | Runs with `-ea` (assertions enabled); no package boilerplate so `class Solution` pastes straight into LeetCode |
| Python | `python3` (3.14) + `pytest` | Shared `ListNode` / `TreeNode` helpers in `python/helpers.py` |

## Structure

```text
.
├── Makefile
├── scripts/new.py
├── cpp/
│   ├── include/leetcode.hpp
│   ├── template.cpp
│   └── problems/
├── java/
│   ├── lib/{ListNode,TreeNode}.java
│   ├── template.java
│   └── problems/
└── python/
    ├── pyproject.toml
    ├── helpers.py
    ├── template.py
    └── problems/
```

## Quickstart

Create stubs for a new problem (defaults to all 3 languages):

```bash
make new ID=20 NAME="Valid Parentheses"
# Or just one language:
make new ID=20 NAME="Valid Parentheses" LANG=py
```

Run a single problem:

```bash
make cpp  FILE=cpp/problems/0001_two_sum.cpp
make java FILE=java/problems/P0001TwoSum.java
make py   FILE=python/problems/test_0001_two_sum.py
```

Run all tests:

```bash
make test        # all languages
make test-cpp
make test-java
make test-py
```

Clean build artifacts:

```bash
make clean
```

## Editor Shortcuts

`.vscode/settings.json`, `.vscode/tasks.json`, and `.vscode/launch.json` are preconfigured so you can build/run or debug the active file directly for C++, Java, or Python.

## Using Shared Helpers

- **C++**: `#include "leetcode.hpp"` provides `ListNode`, `TreeNode`, `lc::make_list`, `lc::list_to_vec`, `lc::free_list`, `lc::make_tree`, `lc::tree_to_vec`, `lc::free_tree`, and `lc::expect_eq`.
- **Java**: `ListNode.fromArray(...)`, `ListNode.toArray(...)`, `TreeNode.fromArray(...)`, `TreeNode.toList(...)` are compiled automatically onto the classpath.
- **Python**: `from helpers import ListNode, TreeNode` provides `.from_list(...)` and `.to_list()` helpers.
