//
// Created by ich on 14 Jun 2026.
//

#include "../../../../core/src/main/libs/header/io.h"
#include "../../../../core/src/main/libs/header/str.h"
#include "../../../../core/src/main/libs/header/dt.h"
#include "../../../../core/src/main/shell/header/shell.h"

char* kernelInit = "\n[KERNEL.BIN]  -> INITIALIZING KERNEL.BIN\r\n\n";

bool_t g_PassWordSet = 0;
char* PassWord = "1234";
char InputPassWord[32];

uint16_t g_bootDrive;

void __cdecl cstart_(uint16_t bootDrive) {

    if (!g_PassWordSet) {
        putstr("\nEnter the system password: ");
        getstr(InputPassWord, sizeof(InputPassWord));

        if (strcmp(InputPassWord, PassWord) == 0) {
            g_PassWordSet = 1;
            goto PW_SUCCESS;
        } else {
            putstr("Wrong password.\r\n");
            for (;;) {}
        }
    }

    PW_SUCCESS:
        g_bootDrive = bootDrive;

    putstr(kernelInit);

    shellInit();

    for (;;) {
    }
}
