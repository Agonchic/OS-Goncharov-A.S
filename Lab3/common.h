#ifndef COMMON_H
#define COMMON_H

#define MAX_LINE 1024
#define MAX_NUMS 256

#define MSG_DATA 1
#define MSG_EOF  2

struct shared_buf {
    int   type;
    int   count;
    float nums[MAX_NUMS];
};

#endif
