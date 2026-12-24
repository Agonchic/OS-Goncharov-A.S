#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <semaphore.h>
#include <errno.h>

#include "common.h"

static void fail(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {
    const char *suffix = (argc > 1) ? argv[1] : "default";

    char shm_name[64];
    char sem_full_name[64];
    char sem_empty_name[64];

    sprintf(shm_name,       "/lab3_shm_v2_%s",   suffix);
    sprintf(sem_full_name,  "/lab3_full_v2_%s",  suffix);
    sprintf(sem_empty_name, "/lab3_empty_v2_%s", suffix);

    int shm_fd = shm_open(shm_name, O_CREAT | O_RDWR, 0666);
    if (shm_fd == -1) fail("shm_open");

    if (ftruncate(shm_fd, sizeof(struct shared_buf)) == -1)
        fail("ftruncate");

    struct shared_buf *shm = mmap(NULL, sizeof(struct shared_buf),
                                  PROT_READ | PROT_WRITE,
                                  MAP_SHARED, shm_fd, 0);
    if (shm == MAP_FAILED) fail("mmap");

    sem_t *sem_full  = sem_open(sem_full_name,  O_CREAT, 0666, 0);
    sem_t *sem_empty = sem_open(sem_empty_name, O_CREAT, 0666, 1);
    if (sem_full == SEM_FAILED || sem_empty == SEM_FAILED)
        fail("sem_open");

    char filename[512];
    printf("Filename: ");
    fflush(stdout);
    if (!fgets(filename, sizeof(filename), stdin)) fail("fgets");
    filename[strcspn(filename, "\n")] = '\0';

    pid_t pid = fork();
    if (pid == -1) fail("fork");

    if (pid == 0) {
        execl("./child", "child", filename, suffix, (char *)NULL);
        perror("execl");
        exit(1);
    }

    printf("Enter numbers (free line - end):\n");
    fflush(stdout);

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin)) {
        if (line[0] == '\n') break;

        if (sem_wait(sem_empty) == -1) fail("sem_wait empty");

        memset(shm, 0, sizeof(*shm));
        shm->type = MSG_DATA;

        int cnt = 0;
        char *tok = strtok(line, " \t\r\n");
        while (tok != NULL && cnt < MAX_NUMS) {
            shm->nums[cnt] = (float)atof(tok);
            cnt++;
            tok = strtok(NULL, " \t\r\n");
        }
        shm->count = cnt;

        if (sem_post(sem_full) == -1) fail("sem_post full");
    }

    if (sem_wait(sem_empty) == -1) fail("sem_wait empty");
    memset(shm, 0, sizeof(*shm));
    shm->type = MSG_EOF;
    if (sem_post(sem_full) == -1) fail("sem_post full");

    int status;
    if (waitpid(pid, &status, 0) == -1) fail("waitpid");

    munmap(shm, sizeof(*shm));
    close(shm_fd);
    shm_unlink(shm_name);

    sem_close(sem_full);
    sem_close(sem_empty);
    sem_unlink(sem_full_name);
    sem_unlink(sem_empty_name);

    printf("Parent: complete\n");
    return 0;
}
