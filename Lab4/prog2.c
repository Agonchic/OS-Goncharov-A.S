#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

typedef float (*sin_fn)(float, float, float);
typedef int   (*prime_fn)(int, int);

typedef struct {
    void     *handle;
    sin_fn    fn;
} SinLib;

typedef struct {
    void     *handle;
    prime_fn  fn;
} PrimeLib;

static SinLib   sin_libs[2];
static PrimeLib prime_libs[2];
static int      current = 0;

static void *load_lib(const char *path) {
    void *h = dlopen(path, RTLD_LAZY);
    if (!h) {
        fprintf(stderr, "dlopen(%s): %s\n", path, dlerror());
        exit(1);
    }
    return h;
}

static void *load_sym(void *h, const char *name) {
    void *s = dlsym(h, name);
    if (!s) {
        fprintf(stderr, "dlsym(%s): %s\n", name, dlerror());
        exit(1);
    }
    return s;
}

int main(void) {
    sin_libs[0].handle = load_lib("./lib_sin_rect.so");
    sin_libs[0].fn     = (sin_fn)load_sym(sin_libs[0].handle, "sin_integral");

    sin_libs[1].handle = load_lib("./lib_sin_trap.so");
    sin_libs[1].fn     = (sin_fn)load_sym(sin_libs[1].handle, "sin_integral");

    prime_libs[0].handle = load_lib("./lib_prime_naive.so");
    prime_libs[0].fn     = (prime_fn)load_sym(prime_libs[0].handle, "prime_count");

    prime_libs[1].handle = load_lib("./lib_prime_sieve.so");
    prime_libs[1].fn     = (prime_fn)load_sym(prime_libs[1].handle, "prime_count");

    printf("prog2: 0 switch | 1 a b e | 2 a b\n");

    char line[256];
    while (fgets(line, sizeof(line), stdin)) {
        char *cmd = strtok(line, " \t\r\n");
        if (!cmd) continue;

        if (strcmp(cmd, "0") == 0) {
            current = 1 - current;
            printf("switched to implementation #%d\n", current + 1);
        } else if (strcmp(cmd, "1") == 0) {
            char *s1 = strtok(NULL, " \t\r\n");
            char *s2 = strtok(NULL, " \t\r\n");
            char *s3 = strtok(NULL, " \t\r\n");
            if (!s1 || !s2 || !s3) { printf("usage: 1 a b e\n"); continue; }
            float a = (float)atof(s1);
            float b = (float)atof(s2);
            float e = (float)atof(s3);
            printf("sin_integral(%g, %g, %g) = %f\n", a, b, e,
                   sin_libs[current].fn(a, b, e));
        } else if (strcmp(cmd, "2") == 0) {
            char *s1 = strtok(NULL, " \t\r\n");
            char *s2 = strtok(NULL, " \t\r\n");
            if (!s1 || !s2) { printf("usage: 2 a b\n"); continue; }
            int a = atoi(s1);
            int b = atoi(s2);
            printf("prime_count(%d, %d) = %d\n", a, b,
                   prime_libs[current].fn(a, b));
        } else {
            printf("unknown command\n");
        }
    }

    dlclose(sin_libs[0].handle);
    dlclose(sin_libs[1].handle);
    dlclose(prime_libs[0].handle);
    dlclose(prime_libs[1].handle);
    return 0;
}
