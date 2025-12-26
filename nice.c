#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/time.h>
#include <sys/resource.h>

int main(int argc, char *argv[])
{
    int pri;
    int user_id;
    int res = -1;
    int nice_value;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <user_id>\n", argv[0]);
        return 1;
    }

    user_id = atoi(argv[1]);

    printf("The user ID provided is %d\n", user_id);

    // Set different nice value for user STUDENT (UID = 1000)
    if (user_id == 1000) {
        nice_value = 10;
    } else {
        nice_value = 5;
    }

    res = setpriority(PRIO_USER, user_id, nice_value);
    printf("setpriority() returned %d, errno is %d. user ID = %d\n", res, errno, user_id);

    pri = getpriority(PRIO_USER, user_id);
    printf("Priority is %d for user ID %d\n", pri, user_id);

    while (1) {};

    return 0;
}
