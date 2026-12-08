class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {

        long long int sum=accumulate(nums.begin(),nums.end(),0LL);

        int n=nums.size();

        long long int minDiff=LONG_MAX;
        int ans=-1;
        long long int prefixSum=0;

        // cout<<sum<<endl;

        for(int i=0;i<n;i++){

            prefixSum+=nums[i];

            // cout<<i<<" "<<prefixSum<<endl;;

            int diff = (prefixSum!=sum) ? abs( (prefixSum/(i+1)) - ((sum-prefixSum)/(n-i-1)) ) : abs((prefixSum/(i+1)));

            if(diff<minDiff){
                minDiff=diff;
                ans=i;
            }

            // cout<<diff<<endl;;

        }


        return ans;
        
    }
};