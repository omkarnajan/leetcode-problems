class Solution {
    public long countGood(int[] nums, int k) {
        long ans = 0; 
        int n = nums.length; 

        int left = 0, right = 0; 

        // for(int i = 0; i < n; i++) {
        //     HashMap<Integer, Integer> freq = new HashMap<>();
        //     long pairs = 0; 
        //     for(int j = i; j < n; j++) {
        //        int count = freq.getOrDefault(nums[j], 0);
        //        pairs += count;

        //        freq.put(nums[j], count+1);
        //         if(pairs >= k) {
        //             ans += (n-j); // all subarrays after j will also have k pairs. 
        //             break;
        //         }

        //     }
        // }

        HashMap<Integer, Integer> freq = new HashMap<>();
        long pairs = 0; 

        while(right < n) {
            int count = freq.getOrDefault(nums[right], 0);
            pairs += count;
            freq.put(nums[right], count+1);
            while(pairs >= k) {
                ans += (n-right);

                int leftCount = freq.get(nums[left]) -1; 
                freq.put(nums[left], leftCount); 
                pairs -= leftCount;
                left++;
            }
            right++;
        }



        return ans; 
    }
}