class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        __uint128_t mask = 0;
        int n = bulbs.size();
        for(int i = 0;i<n;i++){
            mask ^= static_cast<__uint128_t>(1) << bulbs[i];
        }
        vector<int> ans;
        for(int i =0;i<=100;i++){
            if(mask & static_cast<__uint128_t>(1) << i){
                ans.push_back(i);
            }
        }
        return ans;
    }
};