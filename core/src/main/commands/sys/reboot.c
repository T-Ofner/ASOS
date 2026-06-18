//
// Created by ich on 18 Jun 2
//

#include "../../libs/header/x86.h"

void command_reboot(const char* arguments) {
    (void)arguments;

    x86_Reboot();

}
