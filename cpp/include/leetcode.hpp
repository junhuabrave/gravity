#pragma once

#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstdint>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <optional>
#include <queue>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

namespace lc {

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    explicit ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* nxt) : val(x), next(nxt) {}
};

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    explicit TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

inline ListNode* make_list(const std::vector<int>& vals) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int v : vals) {
        tail->next = new ListNode(v);
        tail = tail->next;
    }
    return dummy.next;
}

inline std::vector<int> list_to_vec(const ListNode* head) {
    std::vector<int> out;
    while (head) {
        out.push_back(head->val);
        head = head->next;
    }
    return out;
}

inline void free_list(ListNode* head) {
    while (head) {
        ListNode* nxt = head->next;
        delete head;
        head = nxt;
    }
}

// Builds a binary tree from LeetCode level-order representation (use std::nullopt for null).
inline TreeNode* make_tree(const std::vector<std::optional<int>>& vals) {
    if (vals.empty() || !vals[0].has_value()) return nullptr;
    auto* root = new TreeNode(*vals[0]);
    std::queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < vals.size()) {
        TreeNode* cur = q.front();
        q.pop();
        if (i < vals.size() && vals[i].has_value()) {
            cur->left = new TreeNode(*vals[i]);
            q.push(cur->left);
        }
        ++i;
        if (i < vals.size() && vals[i].has_value()) {
            cur->right = new TreeNode(*vals[i]);
            q.push(cur->right);
        }
        ++i;
    }
    return root;
}

inline std::vector<std::optional<int>> tree_to_vec(const TreeNode* root) {
    std::vector<std::optional<int>> out;
    if (!root) return out;
    std::queue<const TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        const TreeNode* cur = q.front();
        q.pop();
        if (!cur) {
            out.push_back(std::nullopt);
            continue;
        }
        out.push_back(cur->val);
        q.push(cur->left);
        q.push(cur->right);
    }
    while (!out.empty() && !out.back().has_value()) {
        out.pop_back();
    }
    return out;
}

inline void free_tree(TreeNode* root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    delete root;
}

template <typename T>
inline std::string to_string(const std::vector<T>& v) {
    std::ostringstream oss;
    oss << '[';
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << v[i];
    }
    oss << ']';
    return oss.str();
}

template <typename T>
inline void expect_eq(const T& got, const T& expected, std::string_view label = "") {
    if (!(got == expected)) {
        std::cerr << "FAIL";
        if (!label.empty()) std::cerr << " [" << label << "]";
        std::cerr << ": mismatch\n";
        std::exit(1);
    }
}

}  // namespace lc

// Expose LeetCode types globally so Solution code pastes directly into LeetCode.
using lc::ListNode;
using lc::TreeNode;
