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
    ap.shmid = shm.id;
    ap.shmflg = SHM_RND;
    ap.is_attached = false;
    ap.shmaddr = (mDatatype*)shmat(ap.shmid, NULL, ap.shmflg);
    if (ap.shmaddr == (mDatatype*)-1) {
        perror("shmat: shmat failed");
        exit(EXIT_FAILURE);
    } else {
        printf("shmat: ap.shmaddr = %p\n", ap.shmaddr);
        ap.is_attached = true;
    }

    // *(ap.shmaddr) = 1024;
    // *(ap.shmaddr) = 1024.0;
    strcpy(ap.shmaddr, "hello");
    // Check permissions of the current shared memory segment.
    check_shm_status(&shm);

    // Dettach the shared memory segment from the process.
    if (shmdt(ap.shmaddr) == -1) {
        perror("shmdt: shmdt failed");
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
