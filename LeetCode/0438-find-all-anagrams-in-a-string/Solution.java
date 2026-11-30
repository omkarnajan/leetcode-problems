class Solution {
    public List<Integer> findAnagrams(String s, String p) {
        int n = s.length(); 
        int m = p.length();

        List<Integer> ans = new ArrayList<>();

        int [] freqs = new int[26];
        int [] freqp = new int[26]; 


        // lets calculate the frequency of P and first window of the s. 
        if (m > n) return ans;

        for(int i=0; i < m; i++){
            freqs[s.charAt(i) - 'a']++;
            freqp[p.charAt(i) - 'a']++; 
        }

        if (Arrays.equals(freqs, freqp)) {
            ans.add(0);
        }

        for(int i = m; i < n; i++) {
            freqs[s.charAt(i - m) - 'a']--;
            freqs[s.charAt(i) - 'a']++;

            if (Arrays.equals(freqs, freqp)) {
                ans.add(i-m+1); // Need to add the starting index that would be i-m+1 
            }
        }
        return ans; 

    }
}