class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int start = 0; 
        int end = 0;
        unordered_map<char,int> mp;
        int n = s.length();
        int ans = 0;
        while(end < n){
            if(mp.find(s[end]) != mp.end()){
                while(mp[s[end]] > 1){
                    mp[s[start]]--;
                    start++;
                }
                mp[s[end]]++;
                end++;
            }else{
                mp[s[end]]++;
            }
            ans = max(ans, end-start);
        }
        return ans;
    }
};