//  Program C: Creates a string in a shared memory portion.

// Headers.
#include "common.h"

int main(int argc, char* argv[])
{
    shm.key = IPC_PRIVATE; // IPC_PRIVATE is defined in sys/ipc.h
    shm.flg = IPC_CREAT | 0666; // IPC_CREAT is defined in sys/ipc.h
    shm.sz = sizeof(mDatatype) * 8; // Size of the shared memory segment in bytes.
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
    ap.shmaddr = (mDatatype*)shmat(ap.shmid, NULL, ap.shmflg);
    if (ap.shmaddr == (mDatatype*)-1) {
        perror("server......shmat: shmat failed");
        exit(EXIT_FAILURE);
    } else {
        printf("server......shmat: ap.shmaddr = %p\n", ap.shmaddr);
        ap.is_attached = true;
    }

    // Check permissions of the current shared memory segment.
    check_shm_status(&shm);
    // Launch the client.
    char client_cmd[32];
    sprintf(client_cmd, "./client.out %d", shm.id);
    printf("server......Launching %s\n", client_cmd);
    if (system(client_cmd) == -1) {
        exit(EXIT_FAILURE);
    }

    // printf("%d\n", *ap.shmaddr);
    // printf("%f\n", *ap.shmaddr);
    printf("%s\n", ap.shmaddr);
    // Dettach the shared memory segment from the process.
    if (shmdt(ap.shmaddr) == -1) {
        perror("server......shmdt: shmdt failed");
        exit(EXIT_FAILURE);
    } else {
        ap.is_attached = false;
    }

    // Check permissions of the current shared memory segment.
    check_shm_status(&shm);

    // // Remove the shared memory segment.
    // if (shmctl(shm.id, IPC_RMID, &shm.DS) == -1) {
    //     perror("shmctl:IPC_RMID: shmctl failed");
    //     exit(EXIT_FAILURE);
    // }
    exit(EXIT_SUCCESS);
}
