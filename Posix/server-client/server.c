#include <fcntl.h> /*Defines O_* constants*/
#include <stdlib.h>
#include <sys/mman.h> /* For mmap, munmap, shm_open, shm_unlink */
#include <sys/stat.h> /* Defines S_* constants, and the structure of the data
returned by the functions fstat(), lstat(), and stat().*/
#include <stdio.h>
#include <unistd.h> /* For the function: ftruncate()*/

struct _on_shm_t_ {
    char _Alignas(4) c;
    int _Alignas(4) i;
    double _Alignas(8) d;
} on_shm;

/* Define a type. */
typedef struct _on_shm_t_ on_shm_t;

void print_stat_info(struct stat* st)
{
    printf("[S].............................................\n");
    printf("[S]ID of device containing file................:%lu\n", st->st_dev);
    printf("[S]File serial number..........................:%lu\n", st->st_ino);
    printf("[S]Mode of file................................:%d\n", st->st_mode);
    printf("[S]Number of links to the file.................:%lu\n", st->st_nlink);
    printf("[S]User ID of file.............................:%d\n", st->st_uid);
    printf("[S]Group ID of file............................:%d\n", st->st_gid);
    printf("[S]Device ID...................................:%lu\n", st->st_rdev);
    printf("[S]File size in bytes..........................:%ld\n", st->st_size);
    printf("[S]Time of last access.........................:%ld\n", st->st_atime);
    printf("[S]Time of last data modification..............:%ld\n", st->st_mtime);
    printf("[S]Time of last status change..................:%ld\n", st->st_ctime);
    printf("[S]Filesystem-specific preferred I/O block size:%ld\n", st->st_blksize);
    printf("[S]Number of blocks allocated for this object..:%ld\n", st->st_blocks);
}

int main(int argc, char* argv[])
{
    printf("[S]size of on_shm_t: %ld\n", sizeof(on_shm_t));

    /* The shm_open() function shall establish a connection between a shared
     * memory object and a file descriptor. It shall create an open file
     * description that refers to the shared memory object and a file descriptor
     * that refers to that open file description. */
    int fd = shm_open("shm_server", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        exit(EXIT_FAILURE);
    };

    /* Lets look at /dev/shm */
    // system("ls -l /dev/shm");

    /* Set the size of the shared memory object. */
    if (ftruncate(fd, sizeof(on_shm_t)) == -1) {
        exit(EXIT_FAILURE);
    };

    /* Lets look at /dev/shm */
    // system("ls -l /dev/shm");

    struct stat st;
    fstat(fd, &st);
    print_stat_info(&st);

    /* Map shared memory object. */
    on_shm_t* addr;
    if (st.st_size > 0) {
        addr = (on_shm_t*)mmap(NULL, st.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
        /* Check if the addr is a valid one*/
        if (addr == (void*)-1) {
            exit(EXIT_FAILURE);
        }
    }

    /* Let's write something to the memory. */
    addr->i = 1024;
    addr->d = 1024.0;
    addr->c = 'x';

    fstat(fd, &st);
    print_stat_info(&st);

    printf("[S]Running the command: ./client.out shm_server\n");
    system("./client.out shm_server");

    if (close(fd) == -1) {
        exit(EXIT_FAILURE);
    };

    /* Unmap the memory. */
    if (munmap(addr, sizeof(on_shm_t)) == -1) {
        exit(EXIT_FAILURE);
    }

    /* Remove the shared memory. */
    if (shm_unlink("shm_server") == -1) {
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}
