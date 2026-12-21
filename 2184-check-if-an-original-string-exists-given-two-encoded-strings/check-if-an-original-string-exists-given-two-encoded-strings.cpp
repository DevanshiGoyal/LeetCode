class Solution {
public:

    vector<vector<vector<vector<int>>>> dp;

    bool isChar(char ch) {
        return ch >= 'a' && ch <= 'z';
    }

    bool isDigit(char ch) {
        return ch >= '0' && ch <= '9';
    }

    bool allDigits(string& s) {
        for(char ch: s)
            if(isDigit(ch) == false)
                return false;
        return true;
    }

    string getVal(string& s, int idx) {
        int n = s.size();
        // if char
        if(isChar(s[idx])) 
            return string(1, s[idx]);
        // else number
        string number = "";
        while(idx < n && isDigit(s[idx])) {
            number.push_back(s[idx++]);
        }
        return number;
    }

    bool helper(const int i, const int j, const int which, const int rest, string& s1, string& s2) {
        int n = s1.size();
        int m = s2.size();

        if(i == n && j == m)
            return rest == 0;

        if(rest > 0) {
            if(which == 0 && j == m)
                return false;

            if(which == 1 && i == n)
                return false;
        } 
        else if(i == n || j == m) {
            return false;
        }

        if(dp[i][j][which][rest] != -1)
            return dp[i][j][which][rest];

        bool ok = false;
        if(which == 0 && rest) {
            string valj = getVal(s2, j);
            // vs s2 char
            if(allDigits(valj) == 0) {
                ok = helper(i, j+1, 0, rest - 1, s1, s2);
            }
            // vs s2 number
            else {
                int netLen = valj.size();
                for(int pickLen = 1; pickLen <= netLen; pickLen++) {
                    int numVal = stoi(valj.substr(0, pickLen));
                    if(rest >= numVal) {
                        ok |= helper(i, j + pickLen, which, rest - numVal, s1, s2);
                    } else {
                        ok |= helper(i, j + pickLen, 1, numVal - rest, s1, s2);
                    }
                }
            }
        } else if(which == 1 && rest) {
            string vali = getVal(s1, i);
            // vs s1 char
            if(allDigits(vali) == 0) {
                ok = helper(i+1, j, 1, rest - 1, s1, s2);
            }
            // vs s1 num
            else {
                int netLen = vali.size();
                for(int pickLen = 1; pickLen <= netLen; pickLen++) {
                    int numVal = stoi(vali.substr(0, pickLen));
                    if(rest >= numVal) {
                        ok |= helper(i + pickLen, j, which, rest - numVal, s1, s2);
                    } else {
                        ok |= helper(i + pickLen, j, 0, numVal - rest, s1, s2);
                    }
                }
            }
        } else {
            string vali = getVal(s1, i);
            string valj = getVal(s2, j);

            // char vs char
            if(allDigits(vali) == false && allDigits(valj) == false) {
                if(vali[0] != valj[0])
                    ok = false;
                else
                    ok = helper(i+1, j+1, 0, 0, s1, s2);
            }

            // num vs char
            else if(allDigits(vali) == true && allDigits(valj) == false) {
                int netLen = vali.size();
                for(int pickLen = 1; pickLen <= netLen; pickLen++) {
                    int numVal = stoi(vali.substr(0, pickLen));
                    ok |= helper(i + pickLen, j, 0, numVal, s1, s2);
                }
            }

            // char vs num
            else if(allDigits(vali) == false && allDigits(valj) == true) {
                int netLen = valj.size();
                for(int pickLen = 1; pickLen <= netLen; pickLen++) {
                    int numVal = stoi(valj.substr(0, pickLen));
                    ok |= helper(i, j + pickLen, 1, numVal, s1, s2);
                }
            }

            // num vs num
            else {
                int netLeni = vali.size();
                int netLenj = valj.size();
                for(int pickLeni = 1; pickLeni <= netLeni; pickLeni++) {
                    for(int pickLenj = 1; pickLenj <= netLenj; pickLenj++) {
                        int numVali = stoi(vali.substr(0, pickLeni));
                        int numValj = stoi(valj.substr(0, pickLenj));
                        if(numVali >= numValj) {
                            ok |= helper(i + pickLeni, j + pickLenj, 0, numVali - numValj, s1, s2);
                        } else {
                            ok |= helper(i + pickLeni, j + pickLenj, 1, numValj - numVali, s1, s2);
                        }
                    }
                }
            }
        }

        return dp[i][j][which][rest] = ok;
    }

    bool possiblyEquals(string s1, string s2) {
        int n = s1.size(), m = s2.size();
        dp = vector<vector<vector<vector<int>>>>(n + 1, 
            vector<vector<vector<int>>>(m + 1, 
                vector<vector<int>>(2,
                    vector<int>(1000, -1)
                )
            )
        );
        return helper(0, 0, 0, 0, s1, s2);
    }
};