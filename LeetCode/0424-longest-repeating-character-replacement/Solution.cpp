class Solution {
public:
    int characterReplacement(string s, int k) {
        vector<int> freq(26,0);
        int l = 0, r = 0, maxLen = 0, maxFreq = 0;

        while(r < s.size()){
            freq[s[r] - 'A']++;
            maxFreq = max(maxFreq , freq[s[r]-'A']); // check if currfreq is bigger than maxFreq
            if((r-l+1) - maxFreq > k){
                freq[s[l]-'A']--;
                maxFreq = 0;
                l++;
            }

            
            maxLen = max(maxLen, r - l + 1);
            
            r++;
        }
        return maxLen;
    }
};