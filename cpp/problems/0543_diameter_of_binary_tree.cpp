#include "leetcode.hpp"

using namespace std;

// LeetCode 543. Diameter of Binary Tree
// https://leetcode.com/problems/diameter-of-binary-tree/
class Solution {
public:
    int diameterOfBinaryTree(TreeNode* root) {
        int best = 0;
        auto height = [&](auto&& self, TreeNode* node) -> int {
            if (!node) return 0;
            int left = self(self, node->left);
            int right = self(self, node->right);
            best = max(best, left + right);
            return 1 + max(left, right);
        };
        height(height, root);
        return best;
    }
};

int main() {
    Solution sol;

    {
        TreeNode* root = lc::make_tree({1, 2, 3, 4, 5});
        lc::expect_eq(sol.diameterOfBinaryTree(root), 3, "example 1");
        lc::free_tree(root);
    }
    {
        TreeNode* root = lc::make_tree({1, 2});
        lc::expect_eq(sol.diameterOfBinaryTree(root), 1, "example 2");
        lc::free_tree(root);
    }
    {
        TreeNode* root = lc::make_tree({1});
        lc::expect_eq(sol.diameterOfBinaryTree(root), 0, "single node");
        lc::free_tree(root);
    }
    {
        lc::expect_eq(sol.diameterOfBinaryTree(nullptr), 0, "empty tree");
    }
    {
        // Longest path stays entirely inside the left subtree (4-2-5 vs through root).
        TreeNode* root = lc::make_tree({
            1,
            2, 3,
            4, 5, nullopt, nullopt,
            6, nullopt, nullopt, 7,
            8, nullopt, nullopt, 9
        });
        lc::expect_eq(sol.diameterOfBinaryTree(root), 6, "not through root");
        lc::free_tree(root);
    }

    cout << "0543_diameter_of_binary_tree: All tests passed!\n";
    return 0;
}
