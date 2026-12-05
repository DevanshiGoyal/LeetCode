/*
class Solution {
public:
// brute force -->TLE  790/919
    bool checkConsecutive(char a, char b) {
        return abs(a - b) == 1 || (a == 'a' && b == 'z') ||
               (a == 'z' && b == 'a');
    }
    
    string resultingString(string s) {
        bool changed = true;
        while (changed) {
            changed = false;
            string temp;
            int i = 0;
            while (i < s.size()) {
                if (i + 1 < s.size() && checkConsecutive(s[i], s[i + 1])) {
                    changed = true;
                    i += 2;
                    break;
                } else {
                    temp += s[i];
                    i++;
                }
            }
            while (i < s.size()) {
                temp += s[i++];
            }
            s = temp;
        }
        return s;
    }
};
*/

// optimised using stack single pass 
//O(n)
class Solution {
public:
    bool checkConsecutive(char a, char b) {
        return abs(a - b) == 1 || (a == 'a' && b == 'z') ||
               (a == 'z' && b == 'a');
    }
    
    string resultingString(string s) {
        string st;
        for(char c : s) {
            if(!st.empty() && checkConsecutive(c, st.back())) {
                st.pop_back();
            }
            else {
                st.push_back(c);
            }
        }
        return st;
    }
};
