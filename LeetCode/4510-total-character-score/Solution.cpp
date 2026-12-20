class Solution {
public:
    int calculateScore(string word, string chars, vector<int>& limits) {
        vector<int> freq(26,0);
        int   n = word.size();
        for(int i = 0; i < n; i++) {
            freq[word[i] - 'a']++;
        }

        int ans = 0; 
        int m = chars.size(); 

        for(int i = 0; i < m; i++) {
            int f = freq[chars[i]-'a'];
            if(f <= limits[i]) ans+=f;
            else ans += limits[i];
        }

        return ans; 
    }
};