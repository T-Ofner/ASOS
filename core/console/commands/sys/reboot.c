//
// Created by ich on 18 Jun 2026
//

#include "../../../include/arch/x86.h"

void command_reboot(const char* arguments) {
    (void)arguments;

    x86_Reboot();

}
