//
// Created by ich on 21 Jun 2026
//

#include "../../include/asos/kernelpw.h"
#include "../../include/asos/console.h"
#include "../../include/asos/string.h"
#include "../../include/arch/x86.h"

bool_t g_PassWordSet = FALSE;
bool_t g_SystemLocked = FALSE;

static char* PassWord = "1234";
static char InputPassWord[32];
static int8_t PasswordAttempts = 0;

void kernelPasswordPrompt(void) {
    if (g_SystemLocked) {
        x86_Lock();
    }

PW_PROMPT:
    if (!g_PassWordSet) {
        putstr("\nEnter the system password: ");
        getstr(InputPassWord, sizeof(InputPassWord), TRUE);

        if (strcmp(InputPassWord, PassWord) == 0) {
            g_PassWordSet = TRUE;
            goto PW_SUCCESS;
        }

        if (strcmp(InputPassWord, "reboot") == 0) {
            x86_Reboot();
        }

        PasswordAttempts++;
        switch (PasswordAttempts) {
            case 1:
                putstr("Incorrect password. Remaining attempts: (3)\r\n");
                break;
            case 2:
                putstr("Incorrect password. Remaining attempts: (2)\r\n");
                break;
            case 3:
                putstr("Incorrect password. Remaining attempts: (1)\r\n");
                break;
            default:
                putstr("Incorrect password. System Locked.\r\n");
                g_SystemLocked = TRUE;
                x86_Lock();
        }
        goto PW_PROMPT;
    }
PW_SUCCESS:
    return;
}
