class Solution {
public:
    int maxLevel(int x, int fastRate, int slowRate, int t) {

        while (t > 0) {
            if (x >= 70 && t - slowRate >= 0 && x < 100) {
                t -= slowRate;
                x++;
            } else if (x < 70 && t - fastRate >= 0) {
                t -= fastRate;
                x++;
            } else {
                break;
            }
        }
        return x;
    }
};