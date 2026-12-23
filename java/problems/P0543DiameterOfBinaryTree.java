// LeetCode 543. Diameter of Binary Tree
// https://leetcode.com/problems/diameter-of-binary-tree/
class Solution {
    private int best;

    public int diameterOfBinaryTree(TreeNode root) {
        best = 0;
        height(root);
        return best;
    }

    private int height(TreeNode node) {
        if (node == null) {
            return 0;
        }
        int left = height(node.left);
        int right = height(node.right);
        best = Math.max(best, left + right);
        return 1 + Math.max(left, right);
    }
}

public class P0543DiameterOfBinaryTree {
    public static void main(String[] args) {
        Solution sol = new Solution();

        assert sol.diameterOfBinaryTree(TreeNode.fromArray(1, 2, 3, 4, 5)) == 3 : "example 1";
        assert sol.diameterOfBinaryTree(TreeNode.fromArray(1, 2)) == 1 : "example 2";
        assert sol.diameterOfBinaryTree(TreeNode.fromArray(1)) == 0 : "single node";
        assert sol.diameterOfBinaryTree(null) == 0 : "empty tree";

        // Longest path stays entirely inside the left subtree.
        TreeNode notThroughRoot = TreeNode.fromArray(
            1,
            2, 3,
            4, 5, null, null,
            6, null, null, 7,
            8, null, null, 9
        );
        assert sol.diameterOfBinaryTree(notThroughRoot) == 6 : "not through root";

        System.out.println("P0543DiameterOfBinaryTree: All tests passed!");
    }
}
