class Solution {
public:
    int candyDistribution(int numAdults, int numChildren) {
        numChildren+=1;
        int time = 0;
        while(numAdults + numChildren > 0) {
            int available = 12;
            available -= min(4, numAdults);
            int a = min(4, numAdults);
            numAdults -= a;
            numChildren -= available;
            if(numChildren <= 0) {
                return time;
            }
            time += 5;
        }
        return 0;
    }
};