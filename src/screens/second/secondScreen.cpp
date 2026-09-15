#include "screens/second/secondScreen.h"

#include <cstdlib>
#include <string>

#include "shell/shell.h"

#include "components/panel.h"
#include "components/numberInput.h"
#include "theme/tokens.h"
#include "util/comboLock.h"

lv_obj_t* secondScreen = nullptr;
static Shell* shell = nullptr;

/* The three readings found elsewhere in the room, keyed in here. */
struct ParamField
{
    const char* label;
    const char* unit;
    ComboLock lock;
};

static ParamField PARAMS[] = {
    {"FREKVENS", "Hz", {}},
    {"STRØM", "A", {}},
    {"SPÆNDING", "V", {}},
};
static const int PARAM_COUNT = sizeof(PARAMS) / sizeof(PARAMS[0]);

static NumberInput* INPUTS[PARAM_COUNT] = {nullptr};

/* Index into PARAMS/INPUTS currently receiving keypad digits. PARAM_COUNT
 * once every field is solved - passKeypadInputToParameterScreen() then has
 * nothing left to route input into. */
static int selectedIndex = 0;

bool secondScreen_isSucceeded()
{
    return selectedIndex >= PARAM_COUNT;
}

void passKeypadInputToParameterScreen(char key)
{
    if (selectedIndex >= PARAM_COUNT) return;

    ParamField& p = PARAMS[selectedIndex];

    if (!combo_lock_enter_digit(p.lock, key)) return;
    number_input_set_value(INPUTS[selectedIndex], atoi(p.lock.current.c_str()));

    if (p.lock.solved)
    {
        number_input_set_solved(INPUTS[selectedIndex], true);
        number_input_set_selected(INPUTS[selectedIndex], false);

        selectedIndex++;
        if (selectedIndex < PARAM_COUNT)
        {
            number_input_set_selected(INPUTS[selectedIndex], true);
        }
    }
}

void buildSecondScreen()
{
    secondScreen = lv_obj_create(NULL);

    ShellConfig sc;
    sc.phaseTitle = "FASE 2: KERNE PARAMETRE";
    sc.phaseSub = nullptr;
    sc.lockTitle = "FASE 3 LÅST";
    sc.lockSub = "PARAMETRE PÅKRÆVET";
    shell = shell_create(secondScreen, sc);

    lv_obj_t* body = shell->content;

    const int32_t rowH = (CONTENT_H - (PARAM_COUNT - 1) * GAP) / PARAM_COUNT;

    for (int i = 0; i < PARAM_COUNT; i++)
    {
        NumberInputConfig ic;
        ic.x = 0;
        ic.y = i * (rowH + GAP);
        ic.w = CONTENT_W;
        ic.h = rowH;
        ic.label = PARAMS[i].label;
        ic.unit = PARAMS[i].unit;
        ic.value = 0;

        INPUTS[i] = create_number_input(body, ic);
        combo_lock_reset(PARAMS[i].lock, "0000");
    }

    selectedIndex = 0;
    number_input_set_selected(INPUTS[0], true);
}
