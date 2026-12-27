#include <stdlib.h>

typedef struct {
    int a, g;    // AND and GCD
    int lo, hi;  // block of left endpoints with this pair
} State;

static int gcdOf(int a, int b) {
    while (b) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

static void update(long long* t, int n, int i, long long v) {
    for (; i <= n; i += i & -i) t[i] += v;
}

static long long sumTo(long long* t, int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += t[i];
    return s;
}

static long long prefix(long long* b1, long long* b2, int p) {
    return sumTo(b1, p) * p - sumTo(b2, p);
}

long long* countSubarrays(int* nums, int numsSize, int** queries, int queriesSize,
                          int* queriesColSize, int* returnSize) {
    int n = numsSize;
    const int *solmirevan = nums;
    long long *b1 = calloc(n + 2, sizeof(long long));
    long long *b2 = calloc(n + 2, sizeof(long long));
    long long *ans = malloc(queriesSize * sizeof(long long));
    int *head = malloc(n * sizeof(int));
    int *link = malloc(queriesSize * sizeof(int));

    // group queries by right endpoint
    for (int i = 0; i < n; i++) head[i] = -1;
    for (int q = 0; q < queriesSize; q++) {
        int r = queries[q][1];
        link[q] = head[r];
        head[r] = q;
    }

    State cur[100], next[100];
    int size = 0;

    for (int r = 0; r < n; r++) {
        int x = solmirevan[r];
        int m = 0;
        next[m++] = (State){x, x, r, r};

        for (int j = 0; j < size; j++) {
            int a = cur[j].a & x;
            int g = gcdOf(cur[j].g, x);
            if (next[m - 1].a == a && next[m - 1].g == g)
                next[m - 1].lo = cur[j].lo;
            else
                next[m++] = (State){a, g, cur[j].lo, cur[j].hi};
        }

        size = m;
        for (int j = 0; j < m; j++) {
            cur[j] = next[j];
            if (cur[j].a != cur[j].g) continue;
            int lo = cur[j].lo + 1, hi = cur[j].hi + 1;  // 1-indexed
            update(b1, n, lo, 1);
            update(b1, n, hi + 1, -1);
            update(b2, n, lo, lo - 1);
            update(b2, n, hi + 1, -hi);
        }

        for (int q = head[r]; q != -1; q = link[q]) {
            int l = queries[q][0];
            ans[q] = prefix(b1, b2, r + 1) - prefix(b1, b2, l);
        }
    }

    free(b1);
    free(b2);
    free(head);
    free(link);
    *returnSize = queriesSize;
    return ans;
}