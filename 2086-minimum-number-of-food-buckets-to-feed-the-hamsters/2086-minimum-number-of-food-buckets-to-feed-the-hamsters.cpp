class Solution {
public:
    int minimumBuckets(string hamsters) {

        int n=hamsters.size();
        string s=hamsters;
        int ans=0;

        for(int i=0;i<n;i++){

            if(s[i]=='.') continue;

            if(s[i]=='H' && i+1<n && s[i+1]=='.'){
                ans++;
                i+=2;
            }

            else if(s[i]=='H' && i-1>=0 && s[i-1]=='.') ans++;

            else return -1;

        }

        return ans;

        
    }
};