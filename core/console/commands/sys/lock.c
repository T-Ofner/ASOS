//
// Created by ich on 19 Jun 2026
//

#include "../../../include/asos/console.h"
#include "../../../include/asos/kernel.h"
#include "../../../include/arch/x86.h"

void command_lock(const char* arguments) {
    (void)arguments;
    g_SystemLocked = TRUE;
    x86_Lock();
}
