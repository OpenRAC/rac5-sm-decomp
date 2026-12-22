/* RAC5 role
 * Symbol: func_19FB58
 * Name: Soldier_HandleEvent
 * Kind: inferred
 * Subsystem: Enemies / Event handlers
 * Confidence: medium
 * Behavior: Event handler of an actor. Marks its group as pending; when the
 *   sender has class tag 0x9707D8E6 and the actor's strike byte is set, the
 *   hero is damaged once with the amount of the current level while a guard
 *   field of the hero is cleared. Then the remaining time is lowered by the
 *   step, event 6 and 7 switch the group slot on and off and event 10 removes
 *   the actor and returns 3. In mode 13 it returns 1. When no time is left it
 *   is removed on event 11, or pushed with an impulse and put in mode 13, and
 *   3 is returned; otherwise it may enter mode 12 and 2 is returned.
 * Evidence: The steps and constants follow the accepted ShockSoldierMP
 *   handler at LEVEL_18 0x17A088, and D_00203A00 is the level amount table
 *   read with D_002043F0 and func_027298. The class that owns this handler is
 *   not named in the module data seen here.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x19FB58; one complete USA placement
 */

/* LEVEL_09.REL:0x19FB58 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x15A];
    unsigned char pending_15A;
} GroupState;

typedef struct {
    char pad_00[0x58];
    GroupState *state_58;
} Group;

typedef struct {
    char pad_00[0x2C];
    Group *group_2C;
} Info;

typedef struct {
    char pad_00[0x24];
    unsigned int tag_24;
} Class;

typedef struct {
    float v[7];
} Impulse;

typedef struct {
    char pad_00[0x2C];
    float remaining_2C;
    Impulse impulse_30;
    char pad_4C[0x0C];
    int handles_58[4];
    char pad_68[0x30];
    float clock_98;
    char pad_9C[0x0E];
    unsigned char slot_AA;
    char pad_AB[2];
    unsigned char struck_AD;
} State;

typedef struct {
    char pad_00[0x20];
    Vec3 dir_20;
    char pad_2C[4];
    Vec3 pos_30;
    char pad_3C[4];
    Class *class_40;
    char pad_44;
    unsigned char mode_45;
    char pad_46[0x0E];
    Info *info_54;
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
} Actor;

typedef struct {
    char pad_00[0x960];
    unsigned long flags_960;
    char pad_968[0x1C];
    int guard_984;
} Player;

typedef struct {
    float first_00[2][4];
    float second_20[2][4];
} Amounts;

extern Player D_0021C8C0;
extern Amounts D_00203A00[];
extern int D_002043F0;
extern float D_0020F6A0[];
extern float D_0020F6B0[];

extern int func_027298(void);
extern int func_0198A0(int event, int kind, float amount, Vec3 *pos, Vec3 *dir, Actor *from, float extra);
extern void func_1B5FB0(Actor *o, int *handles);
extern void func_0165D8(Actor *o, int on, Group *group, unsigned char slot);
extern void func_079108(Actor *o, int amount);
extern void func_1B4158(Impulse *impulse, Actor *o, const float *origin, const float *direction, Actor *other, float first, float second);
extern void func_19FDF8(Actor *o, unsigned char mode);

static __inline__ float Amount(int column)
{
    return D_00203A00[D_002043F0 - 1].second_20[func_027298()][column];
}

int func_19FB58(Actor *o, int event, int variant, const float *origin, const float *direction, float step, Actor *other)
{
    Info *info = o->info_54;
    State *state = o->state_58;

    info->group_2C->state_58->pending_15A = 1;
    if (other != 0 && other->class_40->tag_24 == 0x9707D8E6 && state->struck_AD != 0) {
        Player *player = &D_0021C8C0;

        if ((player->flags_960 & 0x80000000000UL) == 0) {
            int guard = player->guard_984;

            player->guard_984 = 0;
            func_0198A0(12, 1, Amount(1), &o->pos_30, &o->dir_20, o, 0.0f);
            player->guard_984 = guard;
        }
    }
    state->remaining_2C -= step;
    func_1B5FB0(o, state->handles_58);
    if (event == 6 && 0.0f < state->remaining_2C) {
        func_0165D8(o, 1, info->group_2C, state->slot_AA);
    } else if (event == 7) {
        func_0165D8(o, 0, info->group_2C, state->slot_AA);
    } else if (event == 10) {
        func_079108(o, 1);
        return 3;
    }
    if (o->mode_45 == 13) {
        return 1;
    }
    if (state->remaining_2C <= 0.0f) {
        func_0165D8(o, 0, info->group_2C, state->slot_AA);
        if (event == 11) {
            func_079108(o, 1);
        } else {
            func_1B4158(&state->impulse_30, o, origin, direction, other, D_0020F6A0[variant], D_0020F6B0[variant]);
            o->flags_64 |= 8;
            func_19FDF8(o, 13);
        }
        return 3;
    }
    if (variant != 0 && 3.0f <= state->clock_98) {
        func_19FDF8(o, 12);
        state->clock_98 = 0.0f;
    }
    return 2;
}
