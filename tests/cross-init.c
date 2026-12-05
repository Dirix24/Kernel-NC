// SPDX-License-Identifier: GPL-2.0-only
#include <stdio.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/reboot.h>
#include <sys/utsname.h>
#include <unistd.h>

#ifndef EXPECTED_MACHINE
#error Define EXPECTED_MACHINE
#endif

int main(void)
{
    struct utsname identity;
    volatile unsigned char pages[65536];

    if (uname(&identity) || strcmp(identity.machine, EXPECTED_MACHINE) ||
        mount("proc", "/proc", "proc", 0, NULL) ||
        mount("sysfs", "/sys", "sysfs", 0, NULL)) {
        perror("cross smoke");
        return 1;
    }
    for (size_t i = 0; i < sizeof(pages); ++i)
        pages[i] = (unsigned char)i;
    for (size_t i = 0; i < sizeof(pages); ++i)
        if (pages[i] != (unsigned char)i)
            return 1;
    printf("KERNEL_NC_CROSS_OK %s %s\n", identity.machine, identity.release);
    fflush(stdout);
    sync();
    return reboot(RB_POWER_OFF);
}
