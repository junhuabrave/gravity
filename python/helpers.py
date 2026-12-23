from __future__ import annotations

from collections import deque
from typing import Iterable, Optional


class ListNode:
    def __init__(self, val: int = 0, next: Optional[ListNode] = None) -> None:
        self.val = val
        self.next = next

    @classmethod
    def from_list(cls, values: Iterable[int]) -> Optional[ListNode]:
        dummy = cls()
        tail = dummy
        for v in values:
            tail.next = cls(v)
            tail = tail.next
        return dummy.next

    def to_list(self) -> list[int]:
        out: list[int] = []
        cur: Optional[ListNode] = self
        while cur is not None:
            out.append(cur.val)
            cur = cur.next
        return out


class TreeNode:
    def __init__(
        self,
        val: int = 0,
        left: Optional[TreeNode] = None,
        right: Optional[TreeNode] = None,
    ) -> None:
        self.val = val
        self.left = left
        self.right = right

    @classmethod
    def from_list(cls, values: list[Optional[int]]) -> Optional[TreeNode]:
        if not values or values[0] is None:
            return None
        root = cls(values[0])
        queue: deque[TreeNode] = deque([root])
        i = 1
        while queue and i < len(values):
            cur = queue.popleft()
            if i < len(values) and values[i] is not None:
                cur.left = cls(values[i])
                queue.append(cur.left)
            i += 1
            if i < len(values) and values[i] is not None:
                cur.right = cls(values[i])
                queue.append(cur.right)
            i += 1
        return root

    def to_list(self) -> list[Optional[int]]:
        out: list[Optional[int]] = []
        queue: deque[Optional[TreeNode]] = deque([self])
        while queue:
            cur = queue.popleft()
            if cur is None:
                out.append(None)
                continue
            out.append(cur.val)
            queue.append(cur.left)
            queue.append(cur.right)
        while out and out[-1] is None:
            out.pop()
        return out
