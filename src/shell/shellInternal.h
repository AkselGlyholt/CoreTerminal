#ifndef SHELL_INTERNAL_H
#define SHELL_INTERNAL_H

#include "shell/shell.h"

/* Private to the shell/ module - the three chrome builders shell_create()
 * assembles the screen out of, one per file so each stays scoped to its own
 * strip of the layout instead of all three sharing one long source. */

void build_top_bar(Shell* sh, ShellConfig cfg);
void build_sidebar(Shell* sh);
void build_bottom_bar(Shell* sh, ShellConfig cfg);

#endif /* SHELL_INTERNAL_H */
