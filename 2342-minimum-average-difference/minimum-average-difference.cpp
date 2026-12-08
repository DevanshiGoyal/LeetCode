class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
       //better
       int n=nums.size();
       long long sum=0;
       for(int i=0;i<n;i++){
        sum+=nums[i];
       }

       long long prefix=0;
       long long ans= LLONG_MAX;
       int index=0;

       for(int i=0;i<n;i++){
        prefix+=nums[i];
        sum-=nums[i];
        
        long long leftAvg = prefix/(i+1);
        long long rightAvg=0;

        if(i!=n-1){
            rightAvg = sum/(n-1-i);
        }

        long long diff=abs(leftAvg-rightAvg);

        if(diff<ans){
            ans=diff;
            index=i;
        }
        
       }
    
    return index;
        //brute force
        // int n = nums.size();
        // if (n == 0) return 0;

        // vector<long long> prefix(n, 0);
        // vector<long long> suffix(n, 0);

        // long long leftSum = 0, rightSum = 0;

        // for (int i = 0; i < n; i++) {
        //     leftSum += nums[i];
        //     prefix[i] = leftSum;

        //     rightSum += nums[n - 1 - i];
        //     suffix[n - 1 - i] = rightSum;
        // }

        // long long ans = LLONG_MAX;
        // int index = 0;

        // for (int i = 0; i < n; i++) {
        //     long long leftAvg = prefix[i] / (i + 1);

        //     long long rightAvg = 0;

        //     if (i != n - 1) {
        //         rightAvg = suffix[i + 1] / (n - i - 1);
        //     }

        //     long long avgDiff = abs(leftAvg - rightAvg);

        //     if (avgDiff < ans) {
        //         ans = avgDiff;
        //         index = i;
        //     }
        // }

        // return index;
    }
};