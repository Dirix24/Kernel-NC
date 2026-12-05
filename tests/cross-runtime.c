// SPDX-License-Identifier: GPL-2.0-only
#define _GNU_SOURCE
#include <arpa/inet.h>
#include <fcntl.h>
#include <sched.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/reboot.h>
#include <sys/socket.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <unistd.h>

#ifndef EXPECTED_MACHINE
#error Define EXPECTED_MACHINE
#endif

#ifndef EXPECTED_MODULE
#error Define EXPECTED_MODULE
#endif

static int check_cpu_worker(unsigned int worker, int cpu)
{
    static const uint32_t expected[] = { 0xaf3cef9U, 0xebac29ccU };
    cpu_set_t one;
    CPU_ZERO(&one);
    CPU_SET(cpu, &one);
    if (sched_setaffinity(0, sizeof(one), &one) || sched_getcpu() != cpu)
        return 1;

    uint32_t data = 0x5a17c9e3U ^ worker;
    for (unsigned int round = 0; round < 2000000U; round++) {
        data ^= data << 13;
        data ^= data >> 17;
        data ^= data << 5;
    }
    return data != expected[worker];
}

static int check_cpus(void)
{
    cpu_set_t available;
    if (sched_getaffinity(0, sizeof(available), &available) || CPU_COUNT(&available) < 2)
        return -1;

    pid_t children[2];
    unsigned int workers = 0;
    for (int cpu = 0; cpu < CPU_SETSIZE && workers < 2; cpu++) {
        if (!CPU_ISSET(cpu, &available))
            continue;
        pid_t child = fork();
        if (child == 0)
            _exit(check_cpu_worker(workers, cpu));
        if (child < 0)
            break;
        children[workers++] = child;
    }

    int failed = workers != 2;
    for (unsigned int worker = 0; worker < workers; worker++) {
        int status;
        if (waitpid(children[worker], &status, 0) != children[worker] ||
            !WIFEXITED(status) || WEXITSTATUS(status))
            failed = 1;
    }
    return failed ? -1 : 0;
}

static int check_memory(void)
{
    const size_t size = 16U * 1024U * 1024U;
    void *allocation = malloc(size);
    if (!allocation)
        return -1;

    volatile unsigned char *memory = allocation;
    for (size_t i = 0; i < size; i++)
        memory[i] = (unsigned char)((i >> 12) ^ i);
    int failed = 0;
    for (size_t i = 0; i < size; i++)
        failed |= memory[i] != (unsigned char)((i >> 12) ^ i);
    free(allocation);
    return failed ? -1 : 0;
}

static int check_file(const char *path, const char *expected)
{
    char content[64];
    int fd = open(path, O_RDONLY);
    if (fd < 0)
        return -1;
    ssize_t count = read(fd, content, sizeof(content));
    close(fd);
    return count == (ssize_t)strlen(expected) && !memcmp(content, expected, count) ? 0 : -1;
}

static int check_storage(void)
{
    static const char payload[] = "kernel-nc-guest-write\n";
    if (mount("/dev/vda", "/disk", "ext4", 0, NULL) ||
        check_file("/disk/probe", "kernel-nc-host-fixture\n"))
        return -1;
    int fd = open("/disk/guest", O_WRONLY | O_CREAT | O_EXCL, 0600);
    if (fd < 0)
        return -1;
    int failed = write(fd, payload, sizeof(payload) - 1) != sizeof(payload) - 1 || fsync(fd);
    if (close(fd) || failed || umount("/disk") ||
        mount("/dev/vda", "/disk", "ext4", MS_RDONLY, NULL) ||
        check_file("/disk/guest", payload) || umount("/disk"))
        return -1;
    return 0;
}

static int check_network(void)
{
    static const char payload[] = "kernel-nc-virtio\n";
    struct sockaddr_in peer = { .sin_family = AF_INET, .sin_port = htons(19000) };
    struct timeval limit = { .tv_sec = 10 };
    char response[sizeof(payload) - 1];
    if (inet_pton(AF_INET, "10.0.2.100", &peer.sin_addr) != 1)
        return -1;
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0)
        return -1;
    int failed = setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &limit, sizeof(limit)) ||
                 setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &limit, sizeof(limit)) ||
                 connect(fd, (struct sockaddr *)&peer, sizeof(peer)) ||
                 send(fd, payload, sizeof(payload) - 1, MSG_NOSIGNAL) != sizeof(payload) - 1 ||
                 recv(fd, response, sizeof(response), MSG_WAITALL) != sizeof(response) ||
                 memcmp(response, payload, sizeof(response));
    close(fd);
    return failed ? -1 : 0;
}

static int check_module(void)
{
    int fd = open("/probe.ko", O_RDONLY);
    if (fd < 0)
        return -1;
    long result = syscall(SYS_finit_module, fd, "", 0);
    close(fd);
    return result || access("/sys/module/" EXPECTED_MODULE, F_OK) ? -1 : 0;
}

int main(void)
{
    struct utsname identity;
    if (uname(&identity) || strcmp(identity.machine, EXPECTED_MACHINE) ||
        mount("devtmpfs", "/dev", "devtmpfs", 0, NULL) ||
        mount("sysfs", "/sys", "sysfs", 0, NULL)) {
        fprintf(stderr, "KERNEL_NC_CROSS_RUNTIME_FAILED setup\n");
    } else {
        if (check_cpus()) {
            fprintf(stderr, "KERNEL_NC_CROSS_RUNTIME_FAILED cpu\n");
        } else if (check_memory()) {
            fprintf(stderr, "KERNEL_NC_CROSS_RUNTIME_FAILED memory\n");
        } else if (check_storage()) {
            fprintf(stderr, "KERNEL_NC_CROSS_RUNTIME_FAILED storage\n");
        } else if (check_network()) {
            fprintf(stderr, "KERNEL_NC_CROSS_RUNTIME_FAILED network\n");
        } else if (check_module()) {
            fprintf(stderr, "KERNEL_NC_CROSS_RUNTIME_FAILED module\n");
        } else {
            printf("KERNEL_NC_CROSS_RUNTIME_OK %s %s\n", identity.machine, identity.release);
        }
    }
    fflush(stdout);
    sync();
    return reboot(RB_POWER_OFF);
}
