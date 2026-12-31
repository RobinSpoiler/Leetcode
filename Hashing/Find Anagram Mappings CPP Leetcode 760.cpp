class Solution {
public:
    vector<int> anagramMappings(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int,int> m;
        for(auto i : nums1) {
            m[i]++;
        }
        for(int i = 0; i < nums2.size(); i++){
            m[nums2[i]] = i;
        }
        vector<int> res;
        for(auto i : nums1) {
            auto it = m.find(i);
            res.push_back(it->second);
        }
        return res;
    }
};
