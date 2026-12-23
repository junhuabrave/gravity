#include "leetcode.hpp"

using namespace std;

// LeetCode 1. Two Sum
// https://leetcode.com/problems/two-sum/
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> seen;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            int need = target - nums[i];
            if (auto it = seen.find(need); it != seen.end()) {
                return {it->second, i};
            }
            seen[nums[i]] = i;
        }
        return {};
    }
};

int main() {
    Solution sol;

    {
        vector<int> nums{2, 7, 11, 15};
        lc::expect_eq(sol.twoSum(nums, 9), vector<int>{0, 1}, "example 1");
    }
    {
        vector<int> nums{3, 2, 4};
        lc::expect_eq(sol.twoSum(nums, 6), vector<int>{1, 2}, "example 2");
    }
    {
        vector<int> nums{3, 3};
        lc::expect_eq(sol.twoSum(nums, 6), vector<int>{0, 1}, "example 3");
    }

    cout << "0001_two_sum: All tests passed!\n";
    return 0;
}
