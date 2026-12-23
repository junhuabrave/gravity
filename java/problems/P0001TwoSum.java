import java.util.*;

// LeetCode 1. Two Sum
// https://leetcode.com/problems/two-sum/
class Solution {
    public int[] twoSum(int[] nums, int target) {
        Map<Integer, Integer> seen = new HashMap<>();
        for (int i = 0; i < nums.length; i++) {
            int need = target - nums[i];
            if (seen.containsKey(need)) {
                return new int[] {seen.get(need), i};
            }
            seen.put(nums[i], i);
        }
        return new int[] {};
    }
}

public class P0001TwoSum {
    public static void main(String[] args) {
        Solution sol = new Solution();
        assert Arrays.equals(sol.twoSum(new int[] {2, 7, 11, 15}, 9), new int[] {0, 1}) : "example 1";
        assert Arrays.equals(sol.twoSum(new int[] {3, 2, 4}, 6), new int[] {1, 2}) : "example 2";
        assert Arrays.equals(sol.twoSum(new int[] {3, 3}, 6), new int[] {0, 1}) : "example 3";
        System.out.println("P0001TwoSum: All tests passed!");
    }
}
