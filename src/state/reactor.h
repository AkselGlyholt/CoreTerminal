#ifndef STATE_REACTOR_H
#define STATE_REACTOR_H

/* Reactor stability belongs to the reactor, not to any one screen's Shell.
 * Each screen builds its own Shell instance (see shell_create), so without
 * a home for this outside any single Shell, navigating to a new screen
 * would reset the sidebar to its cold-boot default (18%, critical) instead
 * of wherever the reactor actually stood. */
struct ReactorState
{
    int pct = 18;
    bool ok = false;
    const char* title = "KERNEOVERBELASTNING";
    const char* foot = nullptr;
};

/* The one shared reactor - read by shell_create() to seed a new Shell's
 * sidebar, written by shell_set_stability() whenever it changes. */
ReactorState& reactor_state();

#endif /* STATE_REACTOR_H */
