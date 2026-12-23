/* RAC5 role
 * Symbol: func_178870
 * Name: CheckNightTriggers
 * Kind: descriptive
 * Subsystem: Level script / Day and night
 * Confidence: high
 * Behavior: Tests the player position against the trigger volumes of the day
 *   and night controller. In modes 0 and 3 the first volume that was not used
 *   before and contains the player is marked as used, and the controller
 *   changes to mode 2, the darkening transition. In mode 1 a volume that
 *   contains the player restarts the timer at 1800 and is marked as used. In
 *   mode 2 nothing happens.
 * Evidence: The caller is DayNightController::update, which lowers the light
 *   in mode 2 and rests in mode 1. func_08C780 tells whether a point lies
 *   inside a trigger volume and func_1784E0 changes the mode. The used volumes
 *   are bits of the halfword at 0x14 of the state. That D_002843D0 is the
 *   player record follows from other functions that read its position at 0x30.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x178870; one complete USA placement
 */

/* LEVEL_08.REL:0x178870 */
struct TriggerVolume;

typedef struct {
    char pad00[0x45];
    unsigned char count;
    char pad46[0xE];
    const struct TriggerVolume **volumes;
} TriggerList;

typedef struct {
    TriggerList *triggers;
} Setup;

typedef struct {
    char pad00[0x14];
    unsigned short visited;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0xE];
    Setup *setup;
    State *state;
    char pad5C[0x14];
    float timer;
} Controller;

typedef struct {
    char pad00[0x30];
    float position[4];
} Hero;

extern Hero D_002843D0;

extern int func_08C780(const struct TriggerVolume *volume, const float *point);
extern void func_1784E0(Controller *controller, int mode);

static __inline__ Hero *GetHero(void)
{
    return &D_002843D0;
}

void func_178870(Controller *controller)
{
    float *position = GetHero()->position;
    Setup *setup = controller->setup;
    State *state = controller->state;

    switch (controller->mode) {
    case 0:
    case 3: {
        unsigned int i;
        int bit = 1;
        unsigned int count = setup->triggers->count;

        for (i = 0; i < count; bit <<= 1, i++) {
            const struct TriggerVolume **entry = &setup->triggers->volumes[i];
            const struct TriggerVolume *volume = *entry;

            if (volume == 0) {
                continue;
            }
            if (state->visited & bit) {
                continue;
            }
            if (!func_08C780(volume, position)) {
                continue;
            }
            state->visited |= bit;
            func_1784E0(controller, 2);
            break;
        }
        break;
    }
    case 1: {
        unsigned int i;
        int bit = 1;
        unsigned int count = setup->triggers->count;

        for (i = 0; i < count; bit <<= 1, i++) {
            const struct TriggerVolume **entry = &setup->triggers->volumes[i];
            const struct TriggerVolume *volume = *entry;

            if (volume == 0) {
                continue;
            }
            if (!func_08C780(volume, position)) {
                continue;
            }
            controller->timer = 1800.0f;
            state->visited |= bit;
            break;
        }
        break;
    }
    case 2:
        break;
    }
}
