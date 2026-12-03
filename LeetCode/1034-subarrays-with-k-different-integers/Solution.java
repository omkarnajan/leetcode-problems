class Solution {
    public int subarraysWithKDistinct(int[] nums, int k) {
        return atMost(nums, k) - atMost(nums, k - 1);
    }

    private int atMost(int[] nums, int k) {
        if (k < 0) return 0;

        HashMap<Integer, Integer> freq = new HashMap<>();
        int left = 0;
        int ans = 0;

        for (int right = 0; right < nums.length; right++) {
            // 1. Add nums[right] to the window
            freq.put(nums[right], freq.getOrDefault(nums[right], 0) + 1);

            // 2. Shrink from the left if we exceed k distinct integers
            while (freq.size() > k) {
                int leftFreq = freq.get(nums[left]) - 1;
                if (leftFreq == 0) {
                    freq.remove(nums[left]);
                } else {
                    freq.put(nums[left], leftFreq);
                }
                left++;
            }

            // 3. Every subarray ending at 'right' from 'left..right' is valid
            ans += (right - left + 1);
        }

        return ans;
    }
}