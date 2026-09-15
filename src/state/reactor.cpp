#include "state/reactor.h"

ReactorState& reactor_state()
{
    static ReactorState state;
    return state;
}
