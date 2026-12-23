from typing import Optional

from helpers import TreeNode

# LeetCode 543. Diameter of Binary Tree
# https://leetcode.com/problems/diameter-of-binary-tree/


class Solution:
    def diameterOfBinaryTree(self, root: Optional[TreeNode]) -> int:
        best = 0

        def height(node: Optional[TreeNode]) -> int:
            nonlocal best
            if node is None:
                return 0
            left = height(node.left)
            right = height(node.right)
            best = max(best, left + right)
            return 1 + max(left, right)

        height(root)
        return best


def test_diameter_of_binary_tree() -> None:
    sol = Solution()
    assert sol.diameterOfBinaryTree(TreeNode.from_list([1, 2, 3, 4, 5])) == 3
    assert sol.diameterOfBinaryTree(TreeNode.from_list([1, 2])) == 1
    assert sol.diameterOfBinaryTree(TreeNode.from_list([1])) == 0
    assert sol.diameterOfBinaryTree(None) == 0

    # Longest path stays entirely inside the left subtree.
    not_through_root = TreeNode.from_list(
        [
            1,
            2, 3,
            4, 5, None, None,
            6, None, None, 7,
            8, None, None, 9,
        ]
    )
    assert sol.diameterOfBinaryTree(not_through_root) == 6


if __name__ == "__main__":
    test_diameter_of_binary_tree()
    print("test_0543_diameter_of_binary_tree: All tests passed!")
