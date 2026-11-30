class Solution {
    public long incremovableSubarrayCount(int[] nums) {
        int n = nums.length; 

        int left = 0; 

        while(left + 1 < n && nums[left] < nums[left+1]){
            left++; 
        }

        if(left == n-1) return (long) n * (n+1) / 2; 

        int minRight = n-1;

        while(minRight > 0 && nums[minRight -1] < nums[minRight]) {
            minRight--;
        }

        long ans = n - minRight + 1; 

        int j = minRight;
        for (int i = 0; i <= left; i++) {
            while (j < n && nums[j] <= nums[i]) {
                j++;
            }
            ans += (n - j + 1);
        }

        return ans;


    }
}