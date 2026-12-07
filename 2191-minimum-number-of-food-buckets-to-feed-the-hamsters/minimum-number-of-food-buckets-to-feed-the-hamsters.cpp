class Solution {
public:
    int minimumBuckets(string hamsters) {

        int n = hamsters.size();
        int bucket = 0;

        for (int i = 0; i < n; i++) {
            if (hamsters[i] != 'H') {
                continue;
            }

            if (i > 0 && hamsters[i - 1] == 'B') {
                continue;
            }

            if (i < n - 1 && hamsters[i + 1] == '.') {
                hamsters[i + 1] = 'B';
                bucket++;
            } else if (i > 0 && hamsters[i - 1] == '.') {
                hamsters[i - 1] = 'B';
                bucket++;
            } else {
                return -1;
            }
        }
        return bucket;
    }
};