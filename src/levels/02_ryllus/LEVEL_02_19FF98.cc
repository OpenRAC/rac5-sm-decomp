/* RAC5 role
 * Symbol: func_19FF98
 * Name: UpdateClankHelpManager
 * Kind: descriptive
 * Subsystem: Help texts / Clank section
 * Confidence: high
 * Behavior: Update of the help manager of the Clank section on Ryllus. It
 *   starts when the bot manager becomes active, then shows the texts of the
 *   GadgeBot tutorial in order: punch, bot usage, commands, attack, pickup and
 *   the need for all bots. After that it counts bots that were thrown to a
 *   wrong or a right place, bots on the flinger, on the bridge and on the
 *   column, and shows a text at certain counts. It also explains the follow
 *   and the wait command and, when a bot is lost near the end, the respawn of
 *   the bots.
 * Evidence: The class callback table names Level02ClankHelpManager::update
 *   for this address and the voice names passed with the texts
 *   (hd13_clank_punch, hd22_throw_gbots, hd33_gbots_respawn and others) name
 *   the steps. LEVEL_02_19FBC0 resolves the same 19 links. func_0B9E70 tells
 *   if a text was shown, func_0BA578 clears that mark and func_08B060 is the
 *   point in volume test. The meaning of the mode numbers 0x11, 0x16 and 0x17
 *   is inferred from the texts only.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x19FF98; one complete USA placement
 */

/* LEVEL_02.REL:0x19FF98 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Volume Volume;
typedef struct Object Object;

typedef struct {
    Object *object;
    char pad_04[0x18];
} BotSlot;

typedef struct {
    BotSlot slots[8];
    char pad_E0[0x32];
    unsigned char followed;
    unsigned char waited;
} BotManagerState;

typedef struct {
    char pad_00[0x4C];
    unsigned char target;
} BotState;

struct Object {
    char pad_00[0x30];
    Vec4 position;
    char pad_40[5];
    unsigned char mode;
    char pad_46[0xE];
    union {
        BotManagerState *manager;
        BotState *bot;
    } state;
    char pad_58[0xC];
    unsigned int flags;
};

typedef struct {
    Object *punch_target;
    Volume *usage_zone;
    Object *bots;
    Volume *follow_zone;
    Volume *wait_zone;
    Volume *attack_zone;
    Object *throw_door;
    Volume *throw_zone;
    Object *flinger;
    Object *button_a;
    Object *button_b;
    Object *bridge;
    Volume *bridge_zone;
    Object *column;
    Volume *house_a;
    Volume *house_b;
    Volume *respawn_zone;
    Volume *finish_zone;
    Volume *bot_zone;
    unsigned char missed_throws;
    unsigned char button_throws;
    unsigned char bridge_throws;
    unsigned char column_throws;
    unsigned short stick_frames;
    unsigned short respawn_frames;
    char pad_54[2];
    unsigned char wait_shown;
    unsigned char good_throws;
    unsigned char need_shown;
    unsigned char column_bots;
    unsigned char bridge_done;
    unsigned char finished;
} HelpState;

typedef struct {
    char pad_00[0x45];
    unsigned char mode;
    char pad_46[0xE];
    HelpState *state;
} HelpManager;

extern "C" {
extern char D_0023A298[];
extern char D_0023A2B0[];
extern char D_0023A2C0[];
extern char D_0023A2D8[];
extern char D_0023A2F0[];
extern char D_0023A308[];
extern char D_0023A318[];
extern char D_0023A330[];
extern char D_0023A348[];
extern char D_0023A360[];
extern char D_0023A378[];
extern char D_0023A390[];
extern char D_0023A3B0[];
extern char D_0023A3C8[];
extern char D_0023A3E0[];
extern char D_0023A3F8[];
extern char D_0023A410[];
extern const unsigned char D_0023A718[];

extern float fabsf(float x);
extern float func_015258(float *out, unsigned short stick);
extern void func_01AC80(Vec4 *out);
extern int func_08B060(const Volume *volume, const Vec4 *point);
extern int func_0B9E70(int text);
extern int func_0BA548(char *voice, int text, unsigned int frames);
extern int func_0BA578(int text);
extern unsigned char func_16C230(Object *object);
}

#define ShowFor(voice, text, frames) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 56 bytes shorter */ \
        func_0BA548(voice, text, frames); \
    } while (0)

#define Show(voice, text) ShowFor(voice, text, 0xFFFFFFFF)

static inline bool IsNear(float a, float b, float range)
{
    return fabsf(a - b) <= range;
}

static inline Object *GetBot(Object *manager, int index)
{
    return manager->state.manager->slots[index].object;
}

static inline bool IsBitClear(unsigned char mask, int bit)
{
    return (mask & (1 << bit)) == 0;
}

extern "C" void func_19FF98(HelpManager *manager)
{
    HelpState *state = manager->state;
    Vec4 position;

    if (manager->mode == 0 && state->bots->mode != 0) {
        manager->mode = 1;
        return;
    }
    if (manager->mode != 1)
        return;

    func_01AC80(&position);
    if (!func_0B9E70(-0x15)) {
        if (IsNear(position.y, state->punch_target->position.y, 0.5f))
            Show(D_0023A298, -0x15);
    } else if (!func_0B9E70(-0x16)) {
        if ((state->punch_target->flags & 1) == 0 && func_08B060(state->usage_zone, &position))
            Show(D_0023A2B0, -0x16);
    } else if (!func_0B9E70(-0x17)) {
        if (func_16C230(state->bots) == 3)
            Show(D_0023A2C0, -0x17);
    } else if (!func_0B9E70(-0x1A)) {
        if (func_08B060(state->attack_zone, &position))
            Show(D_0023A2D8, -0x1A);
    } else if (!func_0B9E70(-0x1C)) {
        float stick[2];

        if (!IsNear(func_015258(stick, 0x10), 0.0f, 0.05f)) {
            if (++state->stick_frames >= 30)
                Show(D_0023A2F0, -0x1C);
        }
    } else if (!state->need_shown) {
        if (func_0B9E70(-0x23) && IsNear(position.y, state->column->position.y, 1.0f)) {
            for (unsigned char i = 0; i < 8; i++) {
                Object *bot = GetBot(state->bots, i);

                if (bot) {
                    if (bot->mode == 3)
                        Show(D_0023A308, -0x27);
                    else
                        ShowFor(D_0023A308, -0x27, 0);
                    state->need_shown = 1;
                    break;
                }
            }
        }
    }

    if (state->throw_door->mode) {
        unsigned int targets = 3;

        for (unsigned char i = 0; i < 8; i++) {
            Object *bot = GetBot(state->bots, i);

            if (bot) {
                if (bot->mode == 0x16) {
                    unsigned char target = bot->state.bot->target;
                    unsigned char j;

                    for (j = 0; j < targets; j++) {
                        if (target == D_0023A718[j]) {
                            state->good_throws++;
                            break;
                        }
                    }
                    if (j == targets)
                        state->missed_throws++;
                } else if (bot->mode == 0x17) {
                    state->missed_throws++;
                }
            }
        }
        if (state->good_throws == 0) {
            if (state->missed_throws == 2) {
                Show(D_0023A318, -0x1F);
            } else if (state->missed_throws == 4) {
                func_0BA578(-0x1E);
                Show(D_0023A330, -0x1E);
                state->missed_throws++;
            }
        } else if (state->good_throws == 3) {
            Show(D_0023A348, -0x20);
        }
    } else if (state->flinger->mode) {
        for (unsigned char i = 0; i < 8; i++) {
            Object *bot = GetBot(state->bots, i);

            if (bot && bot->mode == 0x16) {
                if (!state->button_a->mode && !state->button_b->mode)
                    state->button_throws++;
                else
                    state->button_throws = 0;
            }
        }
        if (state->button_throws == 2)
            Show(D_0023A360, -0x21);
        else if (state->button_throws == 4)
            Show(D_0023A378, -0x22);
    } else if (!state->bridge_done && state->bridge->mode) {
        for (unsigned char i = 0; i < 8; i++) {
            Object *bot = GetBot(state->bots, i);

            if (bot && bot->mode == 0x16) {
                if (func_08B060(state->bridge_zone, &bot->position))
                    state->bridge_done = 1;
                else
                    state->bridge_throws++;
            }
        }
        if (state->bridge_throws == 1)
            Show(D_0023A390, -0x23);
        else if (state->bridge_throws == 6)
            Show(D_0023A3B0, -0x24);
    } else if (state->column->mode) {
        for (unsigned char i = 0; i < 8; i++) {
            Object *bot = GetBot(state->bots, i);

            if (bot && IsBitClear(state->column_bots, i) && (bot->mode == 0x16 || bot->mode == 0x11)) {
                if (!func_08B060(state->house_a, &bot->position) && !func_08B060(state->house_b, &bot->position))
                    state->column_throws++;
                else
                    state->respawn_frames = 0;
                if (bot->mode == 0x11)
                    state->column_bots |= 1 << i;
            }
        }
        if (state->column_throws == 3)
            Show(D_0023A3C8, -0x26);
    }

    if (!state->wait_shown && state->good_throws >= 3 && func_08B060(state->throw_zone, &position)) {
        for (unsigned char i = 0; i < 8; i++) {
            Object *bot = GetBot(state->bots, i);

            if (bot->mode) {
                if (bot->mode == 3) {
                    func_0BA578(-0x19);
                    Show(D_0023A3E0, -0x19);
                }
                state->wait_shown = 1;
                break;
            }
        }
    } else if (!func_0B9E70(-0x18)) {
        if (!state->bots->state.manager->followed && func_08B060(state->follow_zone, &position))
            Show(D_0023A3F8, -0x18);
    } else if (!func_0B9E70(-0x19)) {
        if (!state->bots->state.manager->waited && func_08B060(state->wait_zone, &position))
            Show(D_0023A3E0, -0x19);
    }

    if (!state->finished && func_08B060(state->respawn_zone, &position)) {
        if (func_08B060(state->finish_zone, &position)) {
            state->finished = 1;
        } else if (!func_0B9E70(-0x2B) || ++state->respawn_frames > 900) {
            BotSlot *slots = state->bots->state.manager->slots;
            int lost = 0;

            for (int k = 0; k < 8; k++) {
                Object *bot = slots[k].object;

                if (bot && (!bot->mode || func_08B060(state->bot_zone, &bot->position))) {
                    lost = 1;
                    break;
                }
            }
            if (lost) {
                state->respawn_frames = 0;
                func_0BA578(-0x2B);
                Show(D_0023A410, -0x2B);
            }
        }
    }
}
