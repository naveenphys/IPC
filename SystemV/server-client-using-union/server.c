//  Program C: Creates a string in a shared memory portion.

// Headers.
#include "common.h"

int main(int argc, char* argv[])
{
    printf("server......enter the datatype stored on shared memory\n");
    printf("server......integer: 0\n");
    printf("server......double: 1\n");
    printf("server......char: 2\n");

    // Read the datatype.
    int datatype;
    scanf("%d", &datatype);

    shm.key = IPC_PRIVATE; // IPC_PRIVATE is defined in sys/ipc.h
    shm.flg = IPC_CREAT | 0666; // IPC_CREAT is defined in sys/ipc.h
    switch (datatype) {
    case INT:
        shm.sz = sizeof(int) * 8;
        break;
    case DOUBLE:
        shm.sz = sizeof(double) * 8;
        break;
    case CHAR:
        shm.sz = sizeof(char) * 8;
        break;
    default:
        printf("server......unknown datatype\n");
        exit(EXIT_FAILURE);
    }
    // Get/create the shared memory segment.
    shm.id = shmget(shm.key, shm.sz, shm.flg);
    if (shm.id == -1) {
        perror("server......shmget: shmget failed");
        exit(EXIT_FAILURE);
    }

    // Attach the segment to the memory allocated to the current process.
    ap.shmid = shm.id;
    ap.shmflg = SHM_RND;
    ap.is_attached = false;
    switch (datatype) {
    case INT:
        ap.shmaddr.iPtr = (int*)shmat(ap.shmid, NULL, ap.shmflg);
        if (ap.shmaddr.iPtr == (int*)-1) {
            perror("server......shmat: shmat failed");
            exit(EXIT_FAILURE);
        }
        printf("server......shmat: ap.shmaddr.iPtr = %p\n", ap.shmaddr.iPtr);
        break;
    case DOUBLE:
        ap.shmaddr.fPtr = (double*)shmat(ap.shmid, NULL, ap.shmflg);
        if (ap.shmaddr.fPtr == (double*)-1) {
            perror("server......shmat: shmat failed");
            exit(EXIT_FAILURE);
        }
        printf("server......shmat: ap.shmaddr.cPtr = %p\n", ap.shmaddr.fPtr);
        break;
    case CHAR:
        ap.shmaddr.cPtr = (char*)shmat(ap.shmid, NULL, ap.shmflg);
        if (ap.shmaddr.cPtr == (char*)-1) {
            perror("server......shmat: shmat failed");
            exit(EXIT_FAILURE);
        }
        printf("server......shmat: ap.shmaddr.cPtr = %p\n", ap.shmaddr.cPtr);
        break;
    }
    ap.is_attached = true;

    // Check permissions of the current shared memory segment.
    check_shm_status(&shm);

    // Launch the client.
    char client_cmd[32];
    sprintf(client_cmd, "./client.out %d %d", shm.id, datatype);
    printf("server......Launching %s\n", client_cmd);
    if (system(client_cmd) == -1) {
        exit(EXIT_FAILURE);
    }

    switch (datatype) {
    case INT:
        printf("server......%d\n", *ap.shmaddr.iPtr);
        break;
    case DOUBLE:
        printf("server......%f\n", *ap.shmaddr.fPtr);
        break;
    case CHAR:
        printf("server......%s\n", ap.shmaddr.cPtr);
        break;
    }

    // Dettach the shared memory segment from the process.
    switch (datatype) {
    case INT:
        if (shmdt(ap.shmaddr.iPtr) == -1) {
            perror("server......shmdt: shmdt failed");
            exit(EXIT_FAILURE);
        }
        break;
    case DOUBLE:
        if (shmdt(ap.shmaddr.fPtr) == -1) {
            perror("server......shmdt: shmdt failed");
            exit(EXIT_FAILURE);
        }
        break;
    case CHAR:
        if (shmdt(ap.shmaddr.cPtr) == -1) {
            perror("server......shmdt: shmdt failed");
            exit(EXIT_FAILURE);
        }
        break;
    }
    ap.is_attached = false;
    // Check permissions of the current shared memory segment.
    check_shm_status(&shm);

    // Remove the shared memory segment.
    if (shmctl(shm.id, IPC_RMID, &shm.DS) == -1) {
        perror("server......shmctl:IPC_RMID: shmctl failed");
        exit(EXIT_FAILURE);
    }
    exit(EXIT_SUCCESS);
}
