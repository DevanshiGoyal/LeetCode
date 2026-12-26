class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        unordered_map<int , int> freq;
        for(int i = 0 ; i<bulbs.size() ; i++){
            freq[bulbs[i]]++;
        } 
        vector<int> ans ;
        for(auto e : freq){
            if(e.second%2==1){
                ans.push_back(e.first);
            }
        }
        sort(ans.begin() , ans.end());
        return ans ;
        
    }
};