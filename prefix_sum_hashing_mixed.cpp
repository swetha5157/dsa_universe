#include<bits/stdc++.h>
using namespace std;


int subarraySumEqualsK(vector<int>& nums, int k) {
    /*
    why we store presum in map and check presum-k in map?
    because if we have a subarray sum that equals k, then the difference between the current prefix sum and a previous prefix sum must equal k.
    eg: [1, 2, 3, 4], k=5
    prefix sum at index 3 (0-based) is 10, and prefix sum at index 1 is 3. The difference is 10 - 3 = 7, which is not equal to k. But if we look at the subarray [2, 3], its sum is 5, which is equal to k.
     The prefix sum at index 2 is 6, and the prefix sum at index 0 is 1. 
     The difference is 6 - 1 = 5, which is equal to k. Therefore, we can use a hash map to store the prefix sums and check if the difference between the current prefix sum and k exists in the map.
    */  
     unordered_map<int,int> mp;
     int presum=0;

     int cnt=0;

     mp [0] = 1;
     for(int i=0;i<nums.size();i++){
        presum+=nums[i];
        cnt+=mp[presum-k];
        mp[presum]++;
     }

     return cnt;
     // this is used to find the number of subarrays with sum equal to k
}

int binarySubarraysWithSumK(vector<int>& nums, int k) {
    unordered_map<int,int> mp;
     int presum=0;

     int cnt=0;

     mp [0] = 1;
     for(int i=0;i<nums.size();i++){
        presum+=nums[i];
        cnt+=mp[presum-k];
        mp[presum]++;
     }

     return cnt;
}


vector<int> distinctDifferenceArray(vector<int>& nums) {
       int n = nums.size();

        vector<int> prefix(n), suffix(n), ans(n);

        unordered_set<int> st;

        // Prefix distinct count
        for(int i = 0; i < n; i++) {
            st.insert(nums[i]);
            prefix[i] = st.size();
        }

        st.clear();

        // Suffix distinct count
        // suffix[i] = distinct elements from i+1 to n-1
        suffix[n-1] = 0;

        st.insert(nums[n-1]);

        for(int i = n - 2; i >= 0; i--) {
            suffix[i] = st.size();
            st.insert(nums[i]);
        }

        // Build answer
        for(int i = 0; i < n; i++) {
            ans[i] = prefix[i] - suffix[i];
        }

        return ans;
    }

//contiguous array - longest subarray with equal number of 0s and 1s
//since this is longest subarray finding store difference, index in map
//consider 0 as -1 and 1 as +1 and do the subarray sum logic while storeing store the least indes possible and dont change once found
//k=0 since we want equal number of 0s and 1s
int findMaxLength(vector<int>& nums) {
       int presum=0; int k=0;
       unordered_map<int,int> mp;int cnt=0;
       mp[0]=-1;
       for(int i=0;i<nums.size();i++){
            if(nums[i]==0) presum+=-1;
            else presum+=nums[i];        
            if(mp.find(presum)!=mp.end()) cnt=max(cnt, i-mp[presum-k]);
            else mp[presum]=i;
       }
       return cnt;
}


//Given an integer array nums and an integer k, return true if nums has a good subarray or false otherwise.

// A good subarray is a subarray where:

// its length is at least two, and
// the sum of the elements of the subarray is a multiple of k.
// Note that:

// A subarray is a contiguous part of the array.
// An integer x is a multiple of k if there exists an integer n such that x = n * k. 0 is always a multiple of k.


bool checkSubarraySum(vector<int>& nums, int k) {
        int n=nums.size();
        int cnt=0; int presum=0;
        unordered_map<int,int>mpp;
        mpp[0]=-1;
        for(int i=0;i<n;i++){
            presum+=nums[i];
            int remainder=presum%k;
            if(mpp.find(remainder)!=mpp.end()) {
            if(i-mpp[remainder]>=2)return true;
            }
            else  mpp[remainder]=i;
        }
        return false;
    }

  int subarraysDivByK(vector<int>& nums, int k) {
         int n=nums.size();
        int cnt=0; int presum=0;
        unordered_map<int,int>mpp;
        mpp[0]=1;
        for(int i=0;i<n;i++){
            presum+=nums[i];
            int remainder=presum%k;
            if(remainder<0) remainder+=k;
            cnt+=mpp[remainder];
            mpp[remainder]++;
        }
        return cnt;
    }

// return true if there exists a subarray with sum equals k and size at least 2
bool subarraySumWithSizeAtLeast2(vector<int>& nums, int k) {
    unordered_map<int,int> mp;
    int presum=0;

    mp[0] = -1; // Initialize with -1 to handle subarrays starting from index 0

    for(int i=0;i<nums.size();i++){
        presum += nums[i];

        if(mp.find(presum - k) != mp.end()) {
            if(i - mp[presum - k] >= 2) {
                return true; // Found a subarray with sum k and size at least 2
            }
        }

        // Store the first occurrence of the prefix sum
        if(mp.find(presum) == mp.end()) {
            mp[presum] = i;
        }
    }

    return false; // No such subarray found
}

// count sum of nice subarrays with exactly k odd numbers
// same as prefix+hashing concept
 int numberOfSubarrays(vector<int>& nums, int k) {
        int n=nums.size();
      long long ans=0;
      for(int i=0;i<n;i++){
        if(nums[i]%2==0) nums[i]=0;
        else nums[i]=1;
      }
      long long prefix=0;
      unordered_map<long long,long long>mp;
      mp[0]=1;
        for(int j=0;j<n;j++){
            prefix+=nums[j];
            if(mp.find(prefix-k)!=mp.end()) ans+=mp[prefix-k];
            mp[prefix]++;
        }
        return ans;
    }
int main(){
    int n;
    cin>>n;

    vector<int> a(n);
    for(int i=0;i<n;i++){
        cin>>a[i];
    }
    int k;
    cin>>k;

    //--< subarray sum equals k >--
   
    cout <<"Subarray sum equals k: " << subarraySumEqualsK(a, k) << endl;

    //--< binary subarrays with sum k >--
    cout<<"Binary subarray with sum k: "<<" "<< binarySubarraysWithSumK(a, k) <<endl;

    //--< distinct difference array >--
    vector<int> ans=distinctDifferenceArray(a);
    cout<<"The distinct difference array is: ";

    for(int i=0;i<ans.size();i++){
        cout<<ans[i]<<" ";
    }

    cout<<endl;

    //--< longest subarray with equal number of 0s and 1s >--
    cout<<"Longest subarray with equal number of 0s and 1s: "<<findMaxLength(a)<<endl;


    //--< continuous subarray sum with k and length is atleast 2 >--
    cout<<"Continuous subarray sum with k and length at least 2: "<<checkSubarraySum(a, k)<<endl;

    //--< subarrays divisible by k >--
    cout<<"Subarrays divisible by k: "<<subarraysDivByK(a, k)<<endl;

    //--< subarray sum with size at least 2 >--
    cout<<"Subarray sum with size at least 2: "<<subarraySumWithSizeAtLeast2(a, k)<<endl;   

    
    //--< count sum of nice subarrays with exactly k odd numbers >--
    cout<<"Count sum of nice subarrays with exactly k odd numbers: "<<numberOfSubarrays(a, k)<<endl;

    return 0;


}