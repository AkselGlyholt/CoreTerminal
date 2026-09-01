#include "screens/second/secondScreen.h"

#include <cstdlib>
#include <string>

#include "shell/shell.h"

#include "components/panel.h"
#include "components/numberInput.h"
#include "theme/tokens.h"

lv_obj_t* secondScreen = nullptr;
static Shell* shell = nullptr;

/* The three readings found elsewhere in the room, keyed in here. */
struct ParamField
{
    const char* label;
    const char* unit;
    std::string currentCode;
    std::string targetCode;
    bool solved;
};

static ParamField PARAMS[] = {
    {"FREKVENS", "Hz", "0000", "1234", false},
    {"STRØM", "A", "0000", "1234", false},
    {"SPÆNDING", "V", "0000", "1234", false},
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
    if (key < '0' || key > '9') return;

    ParamField& p = PARAMS[selectedIndex];

    /* Combination-lock style entry: each new digit enters on the right,
     * the oldest one falls off the left. */
    p.currentCode = p.currentCode.substr(1) + key;
    number_input_set_value(INPUTS[selectedIndex], atoi(p.currentCode.c_str()));

    if (p.currentCode == p.targetCode)
    {
        p.solved = true;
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
    }

    selectedIndex = 0;
    number_input_set_selected(INPUTS[0], true);
}
