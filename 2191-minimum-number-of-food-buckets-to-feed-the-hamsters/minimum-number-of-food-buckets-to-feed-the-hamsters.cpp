class Solution {
public:
    int minimumBuckets(string &street) {
        int n = street.size(),ans=0;
        
		// loop over the string & find index of Houses only
        for(int i=0;i<n;i++)
        {
            if(street[i]=='H')
            {
				// if current house already has bucket on its left then dont do anything
                if((i-1)>=0 && street[i-1]=='X')
                {
                    continue;
                }
				// if current house has empty place on its right then place a bucket at that empty place & increase the bucket count
                else if((i+1)<n && street[i+1]=='.')
                {
                    street[i+1]='X';
                    ans++;
                }
				// if above condition is wrong then check if current house has a empty place on its left & place a bucket there, also increase the count of buckets
                else if((i-1)>=0 && street[i-1]=='.')
                {
                    street[i-1]='X';
                    ans++;
                }
				// if no condition fullfill means there is no answer so return -1
                else
                {
                    ans=-1;
                    break;
                }
            }
        }
        return ans;
    }
};