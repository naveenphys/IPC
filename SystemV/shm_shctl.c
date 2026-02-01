// Program B: Controlling a Shared Memory Segment.

// Headers.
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

void print_ipc_perm(struct ipc_perm* ipcPERM)
{
    // uid  Owner's   user  ID.
    // gid  Owner's   group ID.
    // cuid Creator's user  ID.
    // cgid Creator's group ID.
    // mode Read/write permission.
    // All have the type __U32_TYPE (unsigned int)
    printf("shm_perm.uid:  %u\n", ipcPERM->uid);
    printf("shm_perm.gid:  %u\n", ipcPERM->gid);
    printf("shm_perm.cuid: %u\n", ipcPERM->cuid);
    printf("shm_perm.cgid: %u\n", ipcPERM->cgid);
    printf("shm_perm.mode: %u\n", ipcPERM->mode);
}
void print_shmid_ds(struct shmid_ds* shmidDS)
{
    print_ipc_perm(&shmidDS->shm_perm);
    // shm_segsz: Size of the segment (measured in bytes).
    // shm_atime: Time the last process attached the segment.
    // shm_dtime: Time the last process detached the segment.
    // shm_ctime: Time of the last change to this structure (mode change, etc).
    // shm_cpid: The PID of the creating process.
    // shm_lpid: The PID of the last process to operate on the segment.
    // shm_nattch: Number of processes currently attached to the segment.
    printf("shmid_ds.shm_segsz: %d [bytes]\n", shmidDS->shm_segsz);
    printf("shmid_ds.shm_lpid:  %d\n", shmidDS->shm_lpid);
    printf("shmid_ds.shm_cpid   %d\n", shmidDS->shm_cpid);
    printf("shmid_ds.shm_nattch %d\n", shmidDS->shm_nattch);
    printf("shmid_ds.shm_atime  %d\n", shmidDS->shm_atime);
    printf("shmid_ds.shm_dtime  %d\n", shmidDS->shm_dtime);
    printf("shmid_ds.shm_ctime  %d\n", shmidDS->shm_ctime);
}

int main()
{
    // key to be passed to shmget()
    key_t key = IPC_PRIVATE;
    // shmflg to be passed to shmget()
    int shmflg = IPC_CREAT;

    printf("shmflg:IPC_CREAT      = %d\n", shmflg);
    // 0666 are mode bits (0 stands for octal, 666 are the permission for uid,
    // gid, others).
    // https://www.gnu.org/software/coreutils/manual/html_node/Mode-Structure.html
    // https://www.gnu.org/software/findutils/manual/html_node/find_html/Mode-Bits.html
    shmflg = IPC_CREAT | 0600; // Bit operation "|" is inclusive OR.
    printf("shmflg:IPC_CREAT|0600 = %d\n", shmflg);
    // return value from shmget()
    int shmid;
    // size in bytes to be passed to shmget()
    size_t size = 8;
    // shmget() is used to obtain access to a shared memory segment.
    shmid = shmget(key, size, shmflg);
    if (shmid == -1) {
        perror("shmget: shmget failed");
        exit(EXIT_FAILURE);
    }
    fprintf(stderr, "shmget: shmget returned %d\n", shmid);

    // shmctl() is used to alter the permissions and other characteristics of
    // a shared memory segment. It is prototyped as follows:
    // int shmctl(int shmid, int cmd, struct shmid_ds *buf)
    // Upon successful completion, shmctl() returns 0. Otherwise, it returns -1
    // and errno will be set to indicate the error.

    // The cmd argument is one of following control commands:
    // SHM_LOCK   -- Lock the specified shared memory segment in memory. The
    //               process must have the effective ID of superuser to perform
    //               this command.
    // SHM_UNLOCK -- Unlock the shared memory segment. The process must have the
    //               effective ID of superuser to perform this command.
    // IPC_STAT   -- Return the status information contained in the control
    //               structure and place it in the buffer pointed to by buf. The
    //               process must have read permission on the segment to perform
    //               this command.
    // IPC_SET    -- Set the effective user and group identification and access
    //               permissions. The process must have an effective ID of
    //               owner, creator or superuser to perform this command.
    // IPC_RMID   -- Remove the shared memory segment.

    // buf is a sructure of type struct shmid_ds which is defined in <sys/shm.h>
    // The shmid_ds structure shall contain the following members:
    // struct ipc_perm shm_perm   Operation permission structure.
    // size_t          shm_segsz  Size of segment in bytes.
    // pid_t           shm_lpid   Process ID of last shared memory operation.
    // pid_t           shm_cpid   Process ID of creator.
    // shmatt_t        shm_nattch Number of current attaches.
    // time_t          shm_atime  Time of last shmat().
    // time_t          shm_dtime  Time of last shmdt().
    // time_t          shm_ctime  Time of last change by shmctl().
    // Note: ipc_perm is defined in bits-ipc-perm.h

    // Check permissions of the current shared memory segment.
    struct shmid_ds shmidDS;
    int cmd = SHM_STAT;
    if (shmctl(shmid, cmd, &shmidDS) == -1) {
        perror("shmctl:SHM_STAT: shmctl failed");
        exit(EXIT_FAILURE);
    };

    // List the permissions.
    print_shmid_ds(&shmidDS);

    // Remove the shared memory segment.
    cmd = IPC_RMID;
    if (shmctl(shmid, cmd, &shmidDS) == -1) {
        perror("shmctl:IPC_RMID: shmctl failed");
        exit(EXIT_FAILURE);
    };

    // Check the permission of the memory segment given by shmid.
    // In this case it returns a failure as we have already removed the shared
    // memory segment.
    cmd = SHM_STAT;
    if (shmctl(shmid, SHM_STAT, &shmidDS) == -1) {
        perror("shmctl:SHM_STAT: shmctl failed");
        exit(EXIT_FAILURE);
    };

    exit(EXIT_SUCCESS);
}
