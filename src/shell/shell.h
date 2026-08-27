#ifndef SHELL_H
#define SHELL_H

#include <lvgl.h>

/* The Shell owns everything that persists between screens: the top bar,
 * the right-hand core sidebar and the bottom telemetry bar. Screens only
 * ever build into Shell::content. */
struct Shell {
    lv_obj_t *screen;
    lv_obj_t *content;        /* build your screen body in here */

    /* Top bar */
    lv_obj_t *phasePanel;
    lv_obj_t *phaseIcon;
    lv_obj_t *phaseTitle;
    lv_obj_t *phaseSub;

    lv_obj_t *statusPanel;
    lv_obj_t *statusTitle;
    lv_obj_t *statusSub;

    /* Sidebar */
    lv_obj_t *coreGlow;      /* outer bloom layer   */
    lv_obj_t *coreBody;      /* mid rod body        */
    lv_obj_t *coreFilament;  /* hot centre filament */
    lv_obj_t *stabPanel;
    lv_obj_t *stabIcon;
    lv_obj_t *stabTitle;
    lv_obj_t *stabValue;
    lv_obj_t *stabBar;
    lv_obj_t *stabFoot;

    /* Bottom bar */
    lv_obj_t *lockPanel;
    lv_obj_t *lockIcon;
    lv_obj_t *lockTitle;
    lv_obj_t *lockSub;
    lv_obj_t *lockArrow;
};

struct ShellConfig {
    const char *phaseTitle = "";
    const char *phaseSub   = nullptr;
    const char *lockTitle  = "";
    const char *lockSub    = "";
};

Shell *shell_create(lv_obj_t *screen, ShellConfig cfg);

void shell_set_phase(Shell *sh, const char *title, const char *sub, bool success);
void shell_set_core_status(Shell *sh, const char *title, const char *sub, bool critical);
void shell_set_stability(Shell *sh, int pct, bool ok,
                         const char *title, const char *foot);
void shell_set_phase_lock(Shell *sh, bool unlocked,
                          const char *title, const char *sub);

#endif /* SHELL_H */