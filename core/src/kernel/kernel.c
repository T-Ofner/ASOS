//
// Created by ich on 14 Jun 2026
//

#include "../../include/misc/types.h"
#include "../../include/cli/shell/io.h"
#include "../../include/cli/shell/shell.h"
#include "../../include/libc/string.h"
#include "../../include/arch/x86.h"


uint16_t g_bootDrive;

// cstart_() is the C entry point called after the boot code starts the kernel.
// It stores the BIOS boot drive, checks the system password, and optionally
// enters the command shell.
// If execution reaches the end of the kernel flow, it waits for a key and reboots.
void __cdecl cstart_(const uint16_t bootDrive) {
    g_bootDrive = bootDrive;

    char password[255] = "1234";
    char inputPassword[255];

    putstr("\nEnter the system password (3): ");
    getstr(inputPassword, sizeof(inputPassword), TRUE);
    if (strcmp(inputPassword, password)) {
        putstr("\r\nInvalid Password.\r\n");
        putstr("Enter the system password (2): ");
        getstr(inputPassword, sizeof(inputPassword), TRUE);
        if (strcmp(inputPassword, password)) {
            putstr("\r\nInvalid Password.\r\n");
            putstr("Enter the system password (1): ");
            getstr(inputPassword, sizeof(inputPassword), TRUE);
            if (strcmp(inputPassword, password)) {
                putstr("\r\nInvalid Password.\r\n");
                x86_Lock();
            }
        }
    }

    switchToShell:
    putstr("\r\n");
    putstr("\nEnter the shell? (Y/n): ");

    char input[2];
    getstr(input, sizeof(input), FALSE);

    switch (input[0]) {
        case 'y':
        case 'Y':
        case '\r':
        case '\n':
        case '\0':
            putstr("\r\n");
            shell();
            break;

        case 'n':
        case 'N':
            putstr("\r\n");
            break;

        default:
            putstr("Invalid input.");
            goto switchToShell;
    }
    putstr("\r\nERROR: END OF KERNEL REACHED. PRESS ANY KEY TO REBOOT.\r\n");
    getchr();
    x86_Reboot();
}

