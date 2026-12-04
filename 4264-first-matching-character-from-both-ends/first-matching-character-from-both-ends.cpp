class Solution {
public:
    int firstMatchingIndex(string s) {
        int ind = -1 ;
        int n = s.length();
        for(int i = 0 ; i<n ; i++){
            if(s[i]==s[n-i-1]){
                ind=i;
                break;
            }
        }
        return ind;
        
    }
};