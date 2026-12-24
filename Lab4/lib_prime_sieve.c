#include <stdlib.h>
#include <string.h>

int prime_count(int a, int b) {
    if (a > b) { int t = a; a = b; b = t; }
    if (b < 2) return 0;
    if (a < 2) a = 2;

    int size = b + 1;
    char *sieve = (char *)malloc(size);
    if (!sieve) return -1;
    memset(sieve, 1, size);
    sieve[0] = sieve[1] = 0;

    for (int p = 2; p * p <= b; p++) {
        if (sieve[p]) {
            for (int m = p * p; m <= b; m += p)
                sieve[m] = 0;
        }
    }

    int cnt = 0;
    for (int i = a; i <= b; i++) {
        if (sieve[i]) cnt++;
    }
    free(sieve);
    return cnt;
}
