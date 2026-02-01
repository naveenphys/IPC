//  Program C: Attaching and Detaching a Shared Memory Segment.

// Headers.
#include <errno.h> // https://man7.org/linux/man-pages/man3/errno.3.html
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// https://pubs.opengroup.org/onlinepubs/009696699/basedefs/sys/types.h.html
// Datatypes
#include <sys/types.h>
// https://pubs.opengroup.org/onlinepubs/009696699/basedefs/sys/ipc.h.html
// XSI (X/Open System Interfaces) interprocess communication access structure
#include <sys/ipc.h>
// https://pubs.opengroup.org/onlinepubs/007908799/xsh/ipc.html
// https://pubs.opengroup.org/onlinepubs/009696699/basedefs/sys/shm.h.html
// XSI shared memory facility
#include <sys/shm.h>

#define MAXnap 2 // Maximum number of shared memory segments.

void print_ipc_perm(struct ipc_perm* ipcPERM)
{
    // uid  Owner's   user  ID.
    // gid  Owner's   group ID.
    // cuid Creator's user  ID.
    // cgid Creator's group ID.
    // mode Read/write permission.
    // All have the type __U32_TYPE (unsigned int)
    printf("......shm_perm.uid:  %u\n", ipcPERM->uid);
    printf("......shm_perm.gid:  %u\n", ipcPERM->gid);
    printf("......shm_perm.cuid: %u\n", ipcPERM->cuid);
    printf("......shm_perm.cgid: %u\n", ipcPERM->cgid);
    printf("......shm_perm.mode: %u\n", ipcPERM->mode);
}
void print_shmid_ds(struct shmid_ds* shmidDS)
{
    printf("shmid_ds:\n");
    print_ipc_perm(&shmidDS->shm_perm);
    printf("......shmid_ds.shm_segsz:  %d [bytes]\n", shmidDS->shm_segsz);
    printf("......shmid_ds.shm_lpid:   %d\n", shmidDS->shm_lpid);
    printf("......shmid_ds.shm_cpid:   %d\n", shmidDS->shm_cpid);
    printf("......shmid_ds.shm_nattch: %d\n", shmidDS->shm_nattch);
    printf("......shmid_ds.shm_atime:  %d\n", shmidDS->shm_atime);
    printf("......shmid_ds.shm_dtime:  %d\n", shmidDS->shm_dtime);
    printf("......shmid_ds.shm_ctime:  %d\n", shmidDS->shm_ctime);
}

static struct state { /* Internal record of attached segments. */
    int shmid; /* shmid of attached segment */
    void* shmaddr; /* attach point */
    int shmflg; /* flags used on attach */
    bool is_attached; /*whether the state is attached to a memory segment*/
} ap[MAXnap]; /* State of current attached segments. */

int main(int argc, char* argv[])
{
    // shmat() function attaches the shared memory segment (a shared memory
    // segment or a mapped file to the current "process") associated with the
    // shared memory identifier specified by shmid to the address space of the
    // calling process. The prototype of shmat function is:
    //
    // void *shmat(int shmid, const void *shmaddr, int shmflg);
    //
    // Note that shmat returns a void pointer.
    // Upon successful completion, shmat() will increment the value of
    // shm_nattch in the data structure associated with the shared memory ID
    // of the attached shared memory segment.
    //
    // shmid: The IPC identifier of the shared memory segment.
    // shmaddr: Identifies the segment or file attached at the address specified
    // by the shmaddr (Shared Memory Address) parameter.
    // -- If shmaddr is a null pointer, the segment is attached at the first
    //    available address as selected by the system.
    // -- If shmaddr is not a null pointer and (shmflg &SHM_RND) is non-zero,
    //    the segment is attached at the address given by
    //    (shmaddr-((uintptr_t)shmaddr%SHMLBA))
    //    The character % is the C-language remainder operator.
    // -- If shmaddr is not a null pointer and (shmflg &SHM_RND) is 0, the
    //    segment is attached at the address given by shmaddr.
    // -- The segment is attached for reading if (shmflg &SHM_RDONLY) is
    //    non-zero and the calling process has read permission; otherwise, if it
    //    is 0 and the calling process has read and write permission, the
    //    segment is attached for reading and writing.
    // shmflg: A bit-mask argument that specifies several options. Its value is
    // either 0 or is constructed by logically ORing one or more of the
    // following values.
    // SHM_RDONLY: Specifies read-only mode instead of the default read-write
    //             mode.
    // SHM_RND:    Rounds the address given by the shmaddr parameter to the next
    //             lower segment boundary, if necessary.
    // SHMLBA specifies the low boundary address multiple of a segment. SHMLBA
    // controls minimum alignment at which shared memory segments get attached.
    int failed = 0;
    for (int i = 0; i < MAXnap; ++i) {
        // Flag to be passed to shmat.
        ap[i].shmflg = SHM_RND;
        // We pass a null address, so that the attach happens at the first
        // available address of the corresponding shared memory segment.
        ap[i].shmaddr = NULL;
        ap[i].is_attached = false;
        // Attach the segment.
        ap[i].shmaddr = (int*)shmat(ap[i].shmid, ap[i].shmaddr, ap[i].shmflg);
        if (ap[i].shmaddr == (char*)-1) {
            perror("shmat: shmat failed");
            failed += 1;
        } else {
            printf("shmat: ap[%d].shmaddr = %p\n", i, ap[i].shmaddr);
            ap[i].is_attached = true;
        }
    }

    if (failed != 0) {
        exit(EXIT_FAILURE);
    }

    // Check the status of the shared memory segments.
    for (int i = 0; i < MAXnap; ++i) {
        // Check permissions of the current shared memory segment.
        if (shmctl(ap[i].shmid, cmd, &shmidDS) == -1) {
            perror("shmctl:SHM_STAT: shmctl failed");
        };
        // List the permissions.
        print_shmid_ds(&shmidDS);
    }

    // Dettach the segments.
    failed = 0;
    for (int i = 0; i < MAXnap; ++i) {
        if (ap[i].is_attached == false)
            continue;
        // shmdt() function detaches the shared memory segment located at
        // the address specified by shmaddr from the address space of the
        // calling process. The prototype of shmdt is:
        // int shmdt(const void *shmaddr);
        // Upon successful completion, shmdt() will decrement the value of
        // shm_nattch in the data structure associated with the shared memory ID
        // of the attached shared memory segment and return 0.
        int err = shmdt(ap[i].shmaddr);
        if (err == -1) {
            perror("shmdt: shmdt failed");
            failed += 1;
        } else {
            ap[i].is_attached = false;
        }
    }

    // Check the status of the shared memory segments.
    for (int i = 0; i < MAXnap; ++i) {
        // Check permissions of the current shared memory segment.
        if (shmctl(ap[i].shmid, cmd, &shmidDS) == -1) {
            perror("shmctl:SHM_STAT: shmctl failed");
        };
        // List the permissions.
        print_shmid_ds(&shmidDS);
    }

    if (failed != 0) {
        exit(EXIT_FAILURE);
    }

    // Remove the shared memory segment.
    cmd = IPC_RMID;
    for (int i = 0; i < MAXnap; ++i) {
        if (shmctl(ap[i].shmid, cmd, &shmidDS) == -1) {
            perror("shmctl:IPC_RMID: shmctl failed");
            exit(EXIT_FAILURE);
        }
    }

    exit(EXIT_SUCCESS);
}
