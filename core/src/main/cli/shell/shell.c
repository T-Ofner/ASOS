//
// Created by ich on 29 Jun 2026.

#include "../../../../include/cli/shell/shell.h"
#include "../../../../include/cli/shell/io.h"
#include "../../../../include/cli/command/commands.h"
#include "../../../../include/libc/string.h"
#include "../../../../include/misc/types.h"

// shell() runs the interactive command prompt loop.
// It reads user input, exits when the user enters "Exit",
// and sends any other input to runCommand().
// It returns:
//   0   when the shell exits through the "Exit" command,
//  -1   if the loop stops without using the normal exit path.
int shell(void) {

    bool_t isRunning = TRUE;
    char userInput[255];

    putstr("\r\n");
    while (isRunning) {;
        putstr(">>>  ");
        getstr(userInput, sizeof(userInput), FALSE);

        if (!strcmp(userInput, "Exit")) {
            isRunning = FALSE;
            return 0;
        } else {
            x86_runCommand(userInput);
        }
    }

    return -1;
}
