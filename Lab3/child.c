#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <semaphore.h>

#include "common.h"

static void fail(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <filename> <suffix>\n", argv[0]);
        return 1;
    }
    const char *filename = argv[1];
    const char *suffix   = argv[2];

    char shm_name[64];
    char sem_full_name[64];
    char sem_empty_name[64];

    sprintf(shm_name,       "/lab3_shm_v2_%s",   suffix);
    sprintf(sem_full_name,  "/lab3_full_v2_%s",  suffix);
    sprintf(sem_empty_name, "/lab3_empty_v2_%s", suffix);

    int shm_fd = shm_open(shm_name, O_RDWR, 0666);
    if (shm_fd == -1) fail("shm_open");

    struct shared_buf *shm = mmap(NULL, sizeof(struct shared_buf),
                                  PROT_READ | PROT_WRITE,
                                  MAP_SHARED, shm_fd, 0);
    if (shm == MAP_FAILED) fail("mmap");

    sem_t *sem_full  = sem_open(sem_full_name,  0);
    sem_t *sem_empty = sem_open(sem_empty_name, 0);
    if (sem_full == SEM_FAILED || sem_empty == SEM_FAILED)
        fail("sem_open");

    FILE *out = fopen(filename, "w");
    if (!out) fail("fopen");

    for (;;) {
        if (sem_wait(sem_full) == -1) fail("sem_wait full");

        if (shm->type == MSG_EOF) {
            sem_post(sem_empty);
            break;
        }

        float sum = 0.0f;
        int i;
        for (i = 0; i < shm->count; i++)
            sum += shm->nums[i];

        fprintf(out, "%.6f\n", sum);
        fflush(out);

        if (sem_post(sem_empty) == -1) fail("sem_post empty");
    }

    fclose(out);
    munmap(shm, sizeof(*shm));
    close(shm_fd);
    sem_close(sem_full);
    sem_close(sem_empty);
    return 0;
}
