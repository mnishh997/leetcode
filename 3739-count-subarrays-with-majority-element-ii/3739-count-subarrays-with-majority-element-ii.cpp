#define ll long long

class Solution {
    void update(ll idx, ll l, ll r, ll i, vector<int>& segTree) {
        if(l == r) {
            segTree[idx]++;
            return;
        }
        int mid = l + (r-l)/2;
        if(i <= mid) {
            update(2*idx + 1, l, mid, i, segTree);
        }
        else update(2*idx + 2, mid + 1, r, i, segTree);

        segTree[idx] = segTree[2*idx + 1] + segTree[2*idx + 2];
        return;
    }

    int getCount(int idx, int l, int r, ll s, ll e, vector<int>& segTree) {
        if(e<s)return 0;
        if(l == s && r == e) {
            return segTree[idx];
        }
        int mid = l + (r - l)/2;
        if(e<=mid)return getCount(2*idx + 1, l, mid, s, e, segTree);
        else if(s> mid)return getCount(2*idx + 2, mid + 1, r, s, e, segTree);
        return getCount(2*idx + 1, l, mid, s, mid, segTree) + getCount(2*idx + 2, mid+1, r, mid+1, e, segTree);
    }
    public:
    long long countMajoritySubarrays(vector<int>& nums, int target) {
        reverse(nums.begin(), nums.end());
        nums.push_back(0);
        reverse(nums.begin(), nums.end());
        int n = nums.size();
        vector<int> prefixCount(n, 0);
        if(nums[0] == target)prefixCount[0] = 1;

        for(int i=1;i<n;i++) {
            prefixCount[i] = prefixCount[i-1];
            if(nums[i] == target)prefixCount[i]++;
        }
        int mini = 1e9;
        int maxi = -1e9;
        for(int i=0;i<n;i++) {
            prefixCount[i] = 2*prefixCount[i] - i;
            mini = min(mini, prefixCount[i]);
        }
        
        for(int i=0;i<n;i++) {
            prefixCount[i] -= mini;
            maxi = max(maxi, prefixCount[i]);
        }
        long long res = 0;
        vector<int> segTree(4*maxi + 4, 0);
        update(0, 0, maxi, prefixCount[0], segTree);
        for(int i=1;i<n;i++) {
            int count = getCount(0, 0, maxi, 0, prefixCount[i] - 1, segTree);
            res += count;
            update(0, 0, maxi, prefixCount[i], segTree);
        }
        return res;
    }
};