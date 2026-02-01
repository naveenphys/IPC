//  Program C: Creates a string in a shared memory portion.

// Headers.
#include "common.h"

int main(int argc, char* argv[])
{
    printf("Number of arguments: %d\n", argc);
    for (int i = 0; i < argc; i++) {
        printf("client......argv[%d] = %s\n", i, argv[i]);
    }
    // Attach the segment to the memory allocated to the current process.
    char* ptr;
    shm.id = strtod(argv[1], &ptr);
    int datatype = strtod(argv[2], &ptr);

    ap.shmid = shm.id;
    ap.shmflg = SHM_RND;
    ap.is_attached = false;
    switch (datatype) {
    case INT:
        ap.shmaddr.iPtr = (int*)shmat(ap.shmid, NULL, ap.shmflg);
        if (ap.shmaddr.iPtr == (int*)-1) {
            perror("client......shmat: shmat failed");
            exit(EXIT_FAILURE);
        }
        printf("client......shmat: ap.shmaddr.iPtr = %p\n", ap.shmaddr.iPtr);
        break;
    case DOUBLE:
        ap.shmaddr.fPtr = (double*)shmat(ap.shmid, NULL, ap.shmflg);
        if (ap.shmaddr.fPtr == (double*)-1) {
            perror("client......shmat: shmat failed");
            exit(EXIT_FAILURE);
        }
        printf("client......shmat: ap.shmaddr.fPtr = %p\n", ap.shmaddr.fPtr);
        break;
    case CHAR:
        ap.shmaddr.cPtr = (char*)shmat(ap.shmid, NULL, ap.shmflg);
        if (ap.shmaddr.cPtr == (char*)-1) {
            perror("client......shmat: shmat failed");
            exit(EXIT_FAILURE);
        }
        printf("client......shmat: ap.shmaddr.cPtr = %p\n", ap.shmaddr.cPtr);
        break;
    }

    ap.is_attached = true;

    switch (datatype) {
    case INT:
        *(ap.shmaddr.iPtr) = 1024;
        break;
    case DOUBLE:
        *(ap.shmaddr.fPtr) = 1024.0;
        break;
    case CHAR:
        strcpy(ap.shmaddr.cPtr, "hello world");
        break;
    }

    // Check permissions of the current shared memory segment.
    check_shm_status(&shm);

    // Dettach the shared memory segment from the process.
    switch (datatype) {
    case INT:
        if (shmdt(ap.shmaddr.iPtr) == -1) {
            perror("client......shmdt: shmdt failed");
            exit(EXIT_FAILURE);
        }
        break;
    case DOUBLE:
        if (shmdt(ap.shmaddr.fPtr) == -1) {
            perror("client......shmdt: shmdt failed");
            exit(EXIT_FAILURE);
        }
        break;
    case CHAR:
        if (shmdt(ap.shmaddr.cPtr) == -1) {
            perror("client......shmdt: shmdt failed");
            exit(EXIT_FAILURE);
        }
        break;
    }
    ap.is_attached = false;

    // Check permissions of the current shared memory segment.
    check_shm_status(&shm);

    exit(EXIT_SUCCESS);
}
