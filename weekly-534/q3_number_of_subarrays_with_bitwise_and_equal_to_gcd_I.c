typedef struct {
    int a;          // bitwise AND
    int g;          // GCD
    long long cnt;  // number of subarrays with this pair
} State;

static int gcdOf(int a, int b) {
    while (b) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

long long countSubarrays(int* nums, int numsSize) {
    State cur[100], next[100];
    int curSize = 0;
    long long ans = 0;
    const int *darvenolix = nums;

    for (int i = 0; i < numsSize; i++) {
        int x = darvenolix[i];
        int n = 0;
        next[n++] = (State){x, x, 1};   // subarray [x]

        for (int j = 0; j < curSize; j++) {   // extend earlier subarrays
            int a = cur[j].a & x;
            int g = gcdOf(cur[j].g, x);
            if (next[n - 1].a == a && next[n - 1].g == g)
                next[n - 1].cnt += cur[j].cnt;
            else
                next[n++] = (State){a, g, cur[j].cnt};
        }

        for (int j = 0; j < n; j++) {
            cur[j] = next[j];
            if (cur[j].a == cur[j].g) ans += cur[j].cnt;
        }
        curSize = n;
    }
    return ans;
}