#include "screens/second/secondScreen.h"
#include "shell/shell.h"

#include "components/panel.h"
#include "components/numberInput.h"
#include "theme/tokens.h"

lv_obj_t* secondScreen = nullptr;
static Shell *shell = nullptr;

/* The three readings found elsewhere in the room, keyed in here. */
struct ParamField {
    const char *label;
    const char *unit;
};

static const ParamField PARAMS[] = {
    { "FREKVENS",  "Hz" },
    { "STROEM",    "A"  },
    { "SPAENDING", "V"  },
};
static const int PARAM_COUNT = sizeof(PARAMS) / sizeof(PARAMS[0]);

void buildSecondScreen()
{
    secondScreen = lv_obj_create(NULL);

    ShellConfig sc;
    sc.phaseTitle = "FASE 2: KERNE PARAMETRE";
    sc.phaseSub = nullptr;
    sc.lockTitle = "FASE 3 LAAST";
    sc.lockSub = "PARAMETRE PAAKRAEVET";
    shell = shell_create(secondScreen, sc);

    lv_obj_t *body = shell->content;

    const int32_t rowH = (CONTENT_H - (PARAM_COUNT - 1) * GAP) / PARAM_COUNT;

    for (int i = 0; i < PARAM_COUNT; i++)
    {
        NumberInputConfig ic;
        ic.x     = 0;
        ic.y     = i * (rowH + GAP);
        ic.w     = CONTENT_W;
        ic.h     = rowH;
        ic.label = PARAMS[i].label;
        ic.unit  = PARAMS[i].unit;
        ic.value = 0;

        create_number_input(body, ic);
    }
}
