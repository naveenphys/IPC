#include <fcntl.h> /*Defines O_* constants*/
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h> /* Defines S_* constants, and the structure of the data
returned by the functions fstat(), lstat(), and stat().*/
#include <stdio.h>
#include <unistd.h> /* For the function: ftruncate()*/

#define _SIZE_ 4096

void print_stat_info(struct stat* st)
{
    printf("ID of device containing file................:%lu\n", st->st_dev);
    printf("File serial number..........................:%lu\n", st->st_ino);
    printf("Mode of file................................:%d\n", st->st_mode);
    printf("Number of links to the file.................:%lu\n", st->st_nlink);
    printf("User ID of file.............................:%d\n", st->st_uid);
    printf("Group ID of file............................:%d\n", st->st_gid);
    printf("Device ID...................................:%lu\n", st->st_rdev);
    printf("File size in bytes..........................:%ld\n", st->st_size);
    printf("Time of last access.........................:%ld\n", st->st_atime);
    printf("Time of last data modification..............:%ld\n", st->st_mtime);
    printf("Time of last status change..................:%ld\n", st->st_ctime);
    printf("Filesystem-specific preferred I/O block size:%ld\n", st->st_blksize);
    printf("Number of blocks allocated for this object..:%ld\n", st->st_blocks);
}
int main(int argc, char* argv[])
{
    /* The shm_open() function shall establish a connection between
     a shared memory object and a file descriptor. It shall create
     an open file description that refers to the shared memory
     object and a file descriptor that refers to that open file
     description. */
    int fd = shm_open("shm_segment_b", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        exit(EXIT_FAILURE);
    };

    /* Lets look at /dev/shm */
    system("ls -l /dev/shm");

    /* Set the size of the shared memory object. */
    if (ftruncate(fd, _SIZE_) == -1) {
        exit(EXIT_FAILURE);
    };

    /* Lets look at /dev/shm */
    system("ls -l /dev/shm");

    struct stat st;
    fstat(fd, &st);
    print_stat_info(&st);

    /* Map shared memory object. */
    int* addr;
    if (st.st_size > 0) {
        addr = (int*)mmap(NULL, st.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
        /* Check if the addr is a valid one*/
        if (addr == (void*)-1) {
            exit(EXIT_FAILURE);
        }
    }
    // Let's write something to the memory.
    *addr = 1024;
    printf("Value stored at %p: %d\n", addr, *addr);
    close(fd);
    return EXIT_SUCCESS;
}
