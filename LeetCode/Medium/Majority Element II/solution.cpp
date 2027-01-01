class Solution {
public:
    vector<int> majorityElement(vector<int>& nums) {
        vector<int> list;
        map<int, int> mpp;
        int n = nums.size();
        int min = int(n/3) + 1;

        for(int i = 0; i < n; i++) {
            mpp[nums[i]]++;

            if(mpp[nums[i]] == min) {
                list.push_back(nums[i]);
            }
            if(list.size() == 2) break;
        }
        return list;
    }
};