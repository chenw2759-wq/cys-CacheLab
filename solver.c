/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;
    int E = 0;
int n, i, ok;

for (n = 1; n <= 17; n++) {
    cache_flush();

    for (i = 0; i < n; i++) {
        cache_load((uint32_t)i << (b + 10));
    }

    ok = 1;
    for (i = 0; i < n; i++) {
        if (!cache_load((uint32_t)i << (b + 10))) {
            ok = 0;
            break;
        }
    }

    if (!ok) {
        E = n - 1;
        break;
    }
}
int s = 0;
int k;

for (k = 1; k <= 9; k++) {
    cache_flush();

    /* 填满第 0 组 */
    for (i = 0; i < E; i++) {
        cache_load((uint32_t)i << (b + 10));
    }

    /* 探测地址 1 << (b+k) */
    cache_load(1u << (b + k));

    /* 重新读取第 0 组的块 */
    for (i = 0; i < E; i++) {
        if (!cache_load((uint32_t)i << (b + 10))) {
            s = k;
            break;
        }
    }

    if (s != 0)
        break;
}
cache_flush();
cache_store(0);
int write_allocate = cache_load(0);
int policy = POLICY_RANDOM;
int trial;
int lru_votes = 0;
int fifo_votes = 0;

if (E > 1) {
    for (trial = 0; trial < 64; trial++) {
        cache_flush();

        for (i = 0; i < E; i++) {
            cache_load((uint32_t)i << (b + 9));
        }

        cache_load(0);
        cache_load((uint32_t)E << (b + 9));

        if (trial % 2 == 0) {
            if (!cache_load(0))
                fifo_votes++;
        } else {
            if (!cache_load((uint32_t)1 << (b + 9)))
                lru_votes++;
        }
    }

    if (lru_votes >= 28)
        policy = POLICY_LRU;
    else if (fifo_votes >= 28)
        policy = POLICY_FIFO;
    else
        policy = POLICY_RANDOM;
}
    
    report(b, s, E, policy, write_allocate);
}
