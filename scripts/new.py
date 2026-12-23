#!/usr/bin/env python3
"""Scaffold a new LeetCode problem file for C++, Java, and/or Python."""

from __future__ import annotations

import argparse
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def slugify(name: str) -> str:
    return re.sub(r"[^a-z0-9]+", "_", name.lower()).strip("_")


def to_pascal(name: str) -> str:
    return "".join(part.capitalize() for part in re.split(r"[^a-zA-Z0-9]+", name) if part)


def write_if_missing(path: Path, content: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    if path.exists():
        print(f"SKIP (already exists): {path.relative_to(ROOT)}")
        return
    path.write_text(content, encoding="utf-8")
    print(f"CREATED: {path.relative_to(ROOT)}")


def main() -> None:
    parser = argparse.ArgumentParser(description="Create LeetCode problem stubs.")
    parser.add_argument("--id", type=int, required=True, help="LeetCode problem number (e.g. 1)")
    parser.add_argument("--name", required=True, help="Problem title (e.g. 'Two Sum')")
    parser.add_argument(
        "--lang",
        choices=["all", "cpp", "java", "py"],
        default="all",
        help="Language(s) to generate",
    )
    args = parser.parse_args()

    pid = f"{args.id:04d}"
    slug = slugify(args.name)
    url_slug = slug.replace("_", "-")
    pascal = to_pascal(args.name)
    langs = {"cpp", "java", "py"} if args.lang == "all" else {args.lang}

    if "cpp" in langs:
        cpp_content = f"""#include "leetcode.hpp"

using namespace std;

// LeetCode {args.id}. {args.name}
// https://leetcode.com/problems/{url_slug}/
class Solution {{
public:
    // Paste LeetCode method signature here.
}};

int main() {{
    Solution sol;
    (void)sol;
    // lc::expect_eq(sol.solve(...), ..., "example 1");
    cout << "{pid}_{slug}: All tests passed!\\n";
    return 0;
}}
"""
        write_if_missing(ROOT / "cpp" / "problems" / f"{pid}_{slug}.cpp", cpp_content)

    if "java" in langs:
        class_name = f"P{pid}{pascal}"
        java_content = f"""import java.util.*;

// LeetCode {args.id}. {args.name}
// https://leetcode.com/problems/{url_slug}/
class Solution {{
    // Paste LeetCode method signature here.
}}

public class {class_name} {{
    public static void main(String[] args) {{
        Solution sol = new Solution();
        // assert sol.solve(...) == ... : "example 1";
        System.out.println("{class_name}: All tests passed!");
    }}
}}
"""
        write_if_missing(ROOT / "java" / "problems" / f"{class_name}.java", java_content)

    if "py" in langs:
        py_content = f"""from typing import List, Optional

from helpers import ListNode, TreeNode  # noqa: F401

# LeetCode {args.id}. {args.name}
# https://leetcode.com/problems/{url_slug}/


class Solution:
    # Paste LeetCode method signature here.
    pass


def test_{slug}() -> None:
    sol = Solution()
    assert sol is not None


if __name__ == "__main__":
    test_{slug}()
    print("test_{pid}_{slug}: All tests passed!")
"""
        write_if_missing(ROOT / "python" / "problems" / f"test_{pid}_{slug}.py", py_content)


if __name__ == "__main__":
    main()
