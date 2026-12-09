class Solution {
public:
// brute force
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        unordered_map<char, unordered_set<char>> mp;
        for(auto x: mappings) {
            mp[x[0]].insert(x[1]);
        }
        
        int n = s.length(), m = sub.length();
        for(int i = 0; i < n - m + 1; ++i) {
            bool flag = 1;
            for(int j = 0, k = i; j < m; ++j, ++k) {
                if(sub[j] == s[k] or mp[sub[j]].count(s[k])) continue ;
                else {
                    flag = 0;
                    break;
                }
            }
            if(flag) return 1;
        }
        return 0;
    }
};