class Solution {
    public int lengthOfLongestSubstring(String s) {
        int l  = 0, r = 0; 
        int n = s.length(); 
        int ans = 0; 

        Map<Character, Integer> feq = new HashMap<>();

        while(r < n) {
            char c = s.charAt(r);
            feq.put(c, feq.getOrDefault(c, 0) + 1);

            while(feq.get(c) > 1) {
                char leftChar = s.charAt(l);
                feq.put(leftChar, feq.get(leftChar)-1);
                l++;
            }
            ans = Math.max(ans, r-l+1);
            r++;
        }
        return ans; 
    }
}