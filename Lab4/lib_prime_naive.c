static int is_prime_naive(int n) {
    if (n < 2) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    for (int d = 3; d * d <= n; d += 2) {
        if (n % d == 0) return 0;
    }
    return 1;
}

int prime_count(int a, int b) {
    if (a > b) { int t = a; a = b; b = t; }
    int cnt = 0;
    for (int i = a; i <= b; i++) {
        if (is_prime_naive(i)) cnt++;
    }
    return cnt;
}
