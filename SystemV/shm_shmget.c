//  Program A: Accessing a Shared Memory Segment.

// Michael Kerrisk
// The Linux Programming Interface: A Linux and UNIX System Programming Handbook
// Shared memory: Shared memory allows processes to exchange information by
// placing it in a region of memory that is shared between the processes.
// -- The kernel accomplishes this by making page - table entries in each
//    process point to the same pages of RAM.
// -- A process can make data available to other processes by placing it in the
//    shared memory region.
// -- Because communication doesn’t require system calls or data transfer
//    between user memory and kernel memory, shared memory can provide very fast
//    communication.
// SYSVIPC - System V IPC mechanisms.
// POSIX shared memory.
// Memory mappings.
// System V shared memory is an older shared memory API.  POSIX shared memory
// provides a simpler, and better designed interface; on the other hand POSIX
// shared memory is somewhat less widely available (especially on older systems)
// than System V shared memory.
// Headers.

// Inter Process Communication (IPC): SYSVIPC Shared Memory

// Shared memory is an efficient means of passing data between programs.
// One program will create a memory portion which other process (if permitted)
// can access.

// System Interfaces volume of IEEE Std 1003.1-2001
// shmget(): Used by a process to create a shared memory segment.
// shmctl(): Used by the original owner of shared memory segment to
//           provide/remove its ownership to other process. Also to remove it.
//  shmat(): Used for attaching a shared memory segment to a process address
//           space. The process must have approriate permissions to do so. After
//           doing so, the process may read or write to the segment, as allowed
//           by the permission requested in attach operation.
//  shmdt(): Used for detaching a shared memory segment from a process address
//           space. The process must have approriate permissions to do so.
//  A shared memory segment is described by a control structure with a unique ID
//  that points to an area of physical memory. The identifier is known as shmid.

#include <assert.h>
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

int main()
{

    // Great description: https://man7.org/linux/man-pages/man2/shmget.2.html
    // https://www.ibm.com/docs/en/zos/2.4.0?topic=functions-shmget-get-shared-memory-segment
    // https://pubs.opengroup.org/onlinepubs/007908799/xsh/shmget.html
    // shmget() is used to obtain access to a shared memory segment. It is
    // prototyped by:
    // int shmget(key_t key, size_t size, int shmflg)

    // https://www.ibm.com/docs/en/aix/7.3.0?topic=s-shmget-subroutine
    // key to be passed to shmget(): It has either the IPC_PRIVATE value or
    // an IPC key constructed by the ftok subroutine (or by a similar algorithm).
    key_t key = IPC_PRIVATE; // IPC_PRIVATE is defined in sys/ipc.h
    // shmflg to be passed to shmget()
    int shmflg = IPC_CREAT; // IPC_CREAT is defined in sys/ipc.h
    // return value from shmget()
    int shmid_1, shmid_2;
    // size in bytes to be passed to shmget()
    size_t size = 8;

    // shmget() returns the identifier of the System V shared memory segment
    // associated with the value of the argument key. It may be used either to
    // obtain the identifier of a previously created shared memory segment (when
    // shmflg is zero and key does not have the value IPC_PRIVATE), or to create
    // a new set. A shared memory identifier, associated data structure and
    // shared memory segment of at least size bytes, are created for key if one
    // of the following is true:
    // 1. The argument key is equal to IPC_PRIVATE.
    // 2. The argument key does not already have a shared memory identifier
    // associated with it and shmflg = IPC_CREAT is non-zero.
    // Note: The least significant 9 bits of shmflg specify the permissions
    // granted to the owner, group, and others.
    // Upon successful completion, shmget() returns a non-negative
    // integer, namely a shared memory identifier; otherwise, it returns -1.

    // Note: Unlike a file descriptor which is a process attribute, an IPC
    // identifier is a property of the object itself and is visible system-wide.
    shmid_1 = shmget(key, size, shmflg);
    if (shmid_1 == -1) {
        perror("shmget: shmget failed");
        exit(EXIT_FAILURE);
    }

    // Create another shared memory segment.
    shmid_2 = shmget(key, size, shmflg);
    if (shmid_2 == -1) {
        perror("shmget: shmget failed");
        exit(EXIT_FAILURE);
    }

    fprintf(stderr, "shmget: shmget returned %d\n", shmid_1);
    fprintf(stderr, "shmget: shmget returned %d\n", shmid_2);

    struct shmid_ds shmidDS;
    assert(shmctl(shmid_1, IPC_RMID, &shmidDS) != -1);
    assert(shmctl(shmid_2, IPC_RMID, &shmidDS) != -1);

    exit(EXIT_SUCCESS);
}

// https://www.ibm.com/docs/en/aix/7.3.0?topic=s-shmget-subroutine
// Note: Once created, a shared memory segment is deleted only when the system
// reboots or by issuing the ipcrm command or using the shmctl subroutine.
