#ifndef __COMMON__
// Headers.

// https://man7.org/linux/man-pages/man3/errno.3.html
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// https://pubs.opengroup.org/onlinepubs/009696699/basedefs/sys/types.h.html
#include <sys/types.h>
// https://pubs.opengroup.org/onlinepubs/009696699/basedefs/sys/ipc.h.html
// XSI (X/Open System Interfaces) interprocess communication access structure
#include <sys/ipc.h>
// https://pubs.opengroup.org/onlinepubs/007908799/xsh/ipc.html
// https://pubs.opengroup.org/onlinepubs/009696699/basedefs/sys/shm.h.html
// XSI shared memory facility
#include <sys/shm.h>

#define mDatatype char

enum dtypes {
    INT = 0,
    DOUBLE = 1,
    CHAR = 2
};

// Datatypes:
union ptr_u {
    int* iPtr;
    double* fPtr;
    char* cPtr;
};

// Internal record of shared segments.
struct shm_seg_t {
    // ID of the shared memory segment.
    int id;
    // Key used in call to shmget.
    key_t key;
    // Size of the shared memory segment in bytes.
    int sz;
    // Flag used in call to shmget.
    int flg;
    // Status of the current shared memory segment.
    struct shmid_ds DS;
} shm;

// Internal record of attached segments.
static struct state_t {
    // shmid of attached segment.
    int shmid;
    // Address at the attach point.
    union ptr_u shmaddr;
    // Flags used on attach.
    int shmflg;
    // Whether the state is attached to a memory segment.
    bool is_attached;
} ap; // State of current attached segments.

void print_ipc_perm(struct ipc_perm* ipcPERM)
{
    // uid  Owner's   user  ID.
    // gid  Owner's   group ID.
    // cuid Creator's user  ID.
    // cgid Creator's group ID.
    // mode Read/write permission.
    // All have the type __U32_TYPE (unsigned int)
    printf("server......shm_perm.uid:  %u\n", ipcPERM->uid);
    printf("server......shm_perm.gid:  %u\n", ipcPERM->gid);
    printf("server......shm_perm.cuid: %u\n", ipcPERM->cuid);
    printf("server......shm_perm.cgid: %u\n", ipcPERM->cgid);
    printf("server......shm_perm.mode: %u\n", ipcPERM->mode);
}
void print_shmid_ds(struct shmid_ds* shmidDS)
{
    printf("server......shmid_ds:\n");
    print_ipc_perm(&shmidDS->shm_perm);
    printf("server......shmid_ds.shm_segsz:  %zu [bytes]\n", shmidDS->shm_segsz);
    printf("server......shmid_ds.shm_lpid:   %d\n", shmidDS->shm_lpid);
    printf("server......shmid_ds.shm_cpid:   %d\n", shmidDS->shm_cpid);
    printf("server......shmid_ds.shm_nattch: %d\n", shmidDS->shm_nattch);
    printf("server......shmid_ds.shm_atime:  %ld\n", shmidDS->shm_atime);
    printf("server......shmid_ds.shm_dtime:  %ld\n", shmidDS->shm_dtime);
    printf("server......shmid_ds.shm_ctime:  %ld\n", shmidDS->shm_ctime);
}

void check_shm_status(struct shm_seg_t* shm)
{
    // Check permissions of the current shared memory segment.
    if (shmctl(shm->id, SHM_STAT, &shm->DS) == -1) {
        perror("server......shmctl:SHM_STAT: shmctl failed");
        exit(EXIT_FAILURE);
    };

    // List the permissions.
    print_shmid_ds(&shm->DS);
}
#endif /*__COMMON__*/
