#ifndef DAG_H
#define DAG_H

#define MAX_JOBS 256
#define MAX_DEPS 64
#define MAX_CMD  256

typedef struct {
    int  id;
    char cmd[MAX_CMD];
    int  deps[MAX_DEPS];
    int  dep_count;
} Job;

typedef struct {
    int job_count;
    Job jobs[MAX_JOBS];
} DAG;

#endif
