#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "yaml_parser.h"

static char *trim(char *s) {
    while (*s && isspace((unsigned char)*s)) s++;
    char *end = s + strlen(s);
    while (end > s && isspace((unsigned char)*(end - 1))) *--end = 0;
    return s;
}

static void strip_quotes(char *s) {
    size_t n = strlen(s);
    if (n >= 2 && ((s[0] == '"' && s[n-1] == '"') ||
                   (s[0] == '\'' && s[n-1] == '\''))) {
        memmove(s, s + 1, n - 2);
        s[n - 2] = 0;
    }
}

static int parse_deps(const char *val, int *deps, int max_deps) {
    int cnt = 0;
    const char *p = val;
    while (*p && *p != '[') p++;
    if (*p != '[') return 0;
    p++;
    while (*p && *p != ']') {
        while (*p && (isspace((unsigned char)*p) || *p == ',')) p++;
        if (*p == ']') break;
        char *end = NULL;
        long v = strtol(p, &end, 10);
        if (end == p) break;
        if (cnt < max_deps) deps[cnt++] = (int)v;
        p = end;
    }
    return cnt;
}

int parse_yaml(const char *path, DAG *dag) {
    FILE *f = fopen(path, "r");
    if (!f) { perror("fopen"); return -1; }
    memset(dag, 0, sizeof(*dag));

    char line[512];
    int in_jobs = 0;
    Job *cur = NULL;

    while (fgets(line, sizeof(line), f)) {
        char *s = trim(line);
        if (*s == 0 || *s == '#') continue;

        if (strcmp(s, "jobs:") == 0) { in_jobs = 1; continue; }
        if (!in_jobs) continue;

        if (strncmp(s, "- id:", 5) == 0) {
            if (dag->job_count >= MAX_JOBS) continue;
            cur = &dag->jobs[dag->job_count++];
            memset(cur, 0, sizeof(*cur));
            cur->id = atoi(s + 5);
        } else if (cur && strncmp(s, "cmd:", 4) == 0) {
            strncpy(cur->cmd, trim(s + 4), MAX_CMD - 1);
            strip_quotes(cur->cmd);
        } else if (cur && strncmp(s, "deps:", 5) == 0) {
            cur->dep_count = parse_deps(s + 5, cur->deps, MAX_DEPS);
        }
    }

    fclose(f);
    return 0;
}
