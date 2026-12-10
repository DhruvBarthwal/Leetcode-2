class Solution {
public:
// T.C = O(n) and S.C = O(n)
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int,int> mp;
        int n = nums.size();
        
        for(int i = 0;i<n;i++){
            mp[nums[i]] = i;
        }

        int m = operations.size();
        for(auto &ops : operations){
            int a = ops[0];
            int b = ops[1];
            int idx = mp[a];
            nums[idx] = b;
            mp.erase(a);
            mp[b] = idx;
        }
        return nums;
    }
};