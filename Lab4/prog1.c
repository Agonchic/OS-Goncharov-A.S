#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern float sin_integral(float a, float b, float e);
extern int   prime_count(int a, int b);

int main(void) {
    char line[256];
    printf("prog1: 1 a b e  | 2 a b\n");
    while (fgets(line, sizeof(line), stdin)) {
        char *cmd = strtok(line, " \t\r\n");
        if (!cmd) continue;
        if (strcmp(cmd, "1") == 0) {
            char *s1 = strtok(NULL, " \t\r\n");
            char *s2 = strtok(NULL, " \t\r\n");
            char *s3 = strtok(NULL, " \t\r\n");
            if (!s1 || !s2 || !s3) { printf("usage: 1 a b e\n"); continue; }
            float a = (float)atof(s1);
            float b = (float)atof(s2);
            float e = (float)atof(s3);
            printf("sin_integral(%g, %g, %g) = %f\n", a, b, e,
                   sin_integral(a, b, e));
        } else if (strcmp(cmd, "2") == 0) {
            char *s1 = strtok(NULL, " \t\r\n");
            char *s2 = strtok(NULL, " \t\r\n");
            if (!s1 || !s2) { printf("usage: 2 a b\n"); continue; }
            int a = atoi(s1);
            int b = atoi(s2);
            printf("prime_count(%d, %d) = %d\n", a, b, prime_count(a, b));
        } else {
            printf("unknown command\n");
        }
    }
    return 0;
}
