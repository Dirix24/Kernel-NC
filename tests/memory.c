// SPDX-License-Identifier: GPL-2.0-only
#define _DEFAULT_SOURCE
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

static int check_pages(const unsigned char *region, size_t length,
                       size_t page_size, unsigned char expected)
{
    for (size_t offset = 0; offset < length; offset += page_size) {
        if (region[offset] != expected) {
            fprintf(stderr, "Valor inesperado en la página %zu\n", offset / page_size);
            return EXIT_FAILURE;
        }
    }
    return EXIT_SUCCESS;
}

static void write_pages(unsigned char *region, size_t length,
                        size_t page_size, unsigned char value)
{
    for (size_t offset = 0; offset < length; offset += page_size)
        region[offset] = value;
}

int main(void)
{
    const size_t length = 64 * 1024 * 1024;
    long page_size = sysconf(_SC_PAGESIZE);
    if (page_size <= 0) {
        fprintf(stderr, "No se pudo determinar el tamaño de página\n");
        return EXIT_FAILURE;
    }
    unsigned char *region = mmap(NULL, length, PROT_READ | PROT_WRITE,
                                 MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (region == MAP_FAILED) {
        perror("mmap");
        return EXIT_FAILURE;
    }
    if (check_pages(region, length, page_size, 0) != EXIT_SUCCESS)
        return EXIT_FAILURE;
    write_pages(region, length, page_size, 0x5a);

    pid_t child = fork();
    if (child < 0) {
        perror("fork");
        return EXIT_FAILURE;
    }
    if (child == 0) {
        if (check_pages(region, length, page_size, 0x5a) != EXIT_SUCCESS)
            _exit(EXIT_FAILURE);
        write_pages(region, length, page_size, 0xa5);
        _exit(check_pages(region, length, page_size, 0xa5));
    }
    int status;
    if (waitpid(child, &status, 0) != child) {
        perror("waitpid");
        return EXIT_FAILURE;
    }
    if (!WIFEXITED(status) || WEXITSTATUS(status) != EXIT_SUCCESS) {
        fprintf(stderr, "Falló la prueba de memoria del proceso hijo\n");
        return EXIT_FAILURE;
    }
    if (check_pages(region, length, page_size, 0x5a) != EXIT_SUCCESS)
        return EXIT_FAILURE;
    if (munmap(region, length) != 0) {
        perror("munmap");
        return EXIT_FAILURE;
    }
    puts("KERNEL_NC_MEMORY_OK");
    return EXIT_SUCCESS;
}
