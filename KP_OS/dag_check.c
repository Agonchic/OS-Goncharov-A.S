#include <stdio.h>
#include <string.h>
#include "dag_check.h"

static int find_job(const DAG *dag, int id) {
    for (int i = 0; i < dag->job_count; i++)
        if (dag->jobs[i].id == id) return i;
    return -1;
}

static int dfs_cycle(const DAG *dag, int idx, int *state) {
    state[idx] = 1;
    const Job *j = &dag->jobs[idx];
    for (int k = 0; k < j->dep_count; k++) {
        int di = find_job(dag, j->deps[k]);
        if (di < 0) return -1;
        if (state[di] == 1) return -2;
        if (state[di] == 0) {
            int r = dfs_cycle(dag, di, state);
            if (r != 0) return r;
        }
    }
    state[idx] = 2;
    return 0;
}

int dag_validate(const DAG *dag) {
    if (dag->job_count == 0) {
        fprintf(stderr, "DAG: empty list\n");
        return -1;
    }

    int state[MAX_JOBS] = {0};
    for (int i = 0; i < dag->job_count; i++) {
        if (state[i] == 0) {
            int r = dfs_cycle(dag, i, state);
            if (r == -1) { fprintf(stderr, "DAG: unknowm id in deps\n"); return -1; }
            if (r == -2) { fprintf(stderr, "DAG: func found\n"); return -1; }
        }
    }

    int has_start = 0, has_end = 0;
    int has_dep[MAX_JOBS] = {0};
    for (int i = 0; i < dag->job_count; i++) {
        if (dag->jobs[i].dep_count == 0) has_start = 1;
        for (int k = 0; k < dag->jobs[i].dep_count; k++) {
            int di = find_job(dag, dag->jobs[i].deps[k]);
            if (di >= 0) has_dep[di] = 1;
        }
    }
    for (int i = 0; i < dag->job_count; i++)
        if (!has_dep[i]) has_end = 1;

    if (!has_start) { fprintf(stderr, "DAG: no start jonb\n"); return -1; }
    if (!has_end)   { fprintf(stderr, "DAG: no finish jonb\n"); return -1; }

    int visited[MAX_JOBS] = {0};
    int queue[MAX_JOBS], qh = 0, qt = 0;
    queue[qt++] = 0; visited[0] = 1;
    while (qh < qt) {
        int v = queue[qh++];
        for (int i = 0; i < dag->job_count; i++) {
            for (int k = 0; k < dag->jobs[i].dep_count; k++) {
                if (dag->jobs[i].deps[k] == dag->jobs[v].id && !visited[i]) {
                    visited[i] = 1; queue[qt++] = i;
                }
            }
        }
        for (int k = 0; k < dag->jobs[v].dep_count; k++) {
            int di = find_job(dag, dag->jobs[v].deps[k]);
            if (di >= 0 && !visited[di]) { visited[di] = 1; queue[qt++] = di; }
        }
    }
    for (int i = 0; i < dag->job_count; i++) {
        if (!visited[i]) {
            fprintf(stderr, "DAG: bad graf (job %d)\n", dag->jobs[i].id);
            return -1;
        }
    }

    return 0;
}
