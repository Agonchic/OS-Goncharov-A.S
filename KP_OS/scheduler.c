#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include "scheduler.h"

#define ST_PENDING 0
#define ST_DONE    1

static int find_job(const DAG *dag, int id) {
    for (int i = 0; i < dag->job_count; i++)
        if (dag->jobs[i].id == id) return i;
    return -1;
}

static int deps_done(const DAG *dag, const Job *j, int *st) {
    for (int k = 0; k < j->dep_count; k++) {
        int di = find_job(dag, j->deps[k]);
        if (di < 0 || st[di] != ST_DONE) return 0;
    }
    return 1;
}

int run_dag(DAG *dag) {
    int st[MAX_JOBS] = {0};
    int done = 0;

    while (done < dag->job_count) {
        int launched = 0;

        for (int i = 0; i < dag->job_count; i++) {
            if (st[i] != ST_PENDING) continue;
            Job *j = &dag->jobs[i];
            if (!deps_done(dag, j, st)) continue;

            pid_t pid = fork();
            if (pid < 0) { perror("fork"); return -1; }
            if (pid == 0) {
                execl("/bin/sh", "sh", "-c", j->cmd, (char *)NULL);
                _exit(127);
            }

            printf("start job %d (pid %d)\n", j->id, pid);
            int status;
            if (waitpid(pid, &status, 0) == -1) { perror("waitpid"); return -1; }

            if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
                st[i] = ST_DONE;
                done++;
                printf("done job %d\n", j->id);
            } else {
                printf("fail job %d — прерывание DAG\n", j->id);
                return -1;
            }

            launched = 1;
            break;
        }

        if (!launched) {
            fprintf(stderr, "DAG: нет готовых джоб (тупик)\n");
            return -1;
        }
    }
    return 0;
}
