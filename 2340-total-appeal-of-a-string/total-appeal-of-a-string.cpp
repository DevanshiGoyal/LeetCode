class Solution {
public:
    long long appealSum(string s) {
        /*
        // Brute force (TLE on large n)
        int n = s.length();
        long sum = 0;
        for (int i = 0; i < n; i++) {
            unordered_set<char> set ;
            for (int j = i; j < n; j++) {
                set.insert(s[j]);
                sum += set.size();
            }
        }
        return sum ;
        // passed 64/77

        */

        // optimised 
       
        vector<int> last(26, -1);
        long long ans = 0;
        int sum = 0;
        for (int i = 0; i < s.size(); i++) {
            int c = s[i] - 'a';
            sum += i - last[c];
            ans += sum;
            last[c] = i;
        }

        return ans;

    }
};