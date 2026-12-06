class Solution {
    public int findMaxLength(int[] nums) {
        HashMap<Integer, Integer> mp = new HashMap<>(); 
        mp.put(0, -1); 
        int longestArray = 0; 
        int sum = 0; 
        for(int i = 0; i < nums.length; i++) {
            sum += nums[i] == 0 ? -1 : 1; 

            if(mp.containsKey(sum)) {
                longestArray = Math.max(longestArray, i - mp.get(sum)); 
            }else {
                mp.put(sum, i); 
            }

        }

        return longestArray;
    }
}