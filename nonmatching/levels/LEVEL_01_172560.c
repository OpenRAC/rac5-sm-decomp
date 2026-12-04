/* USA LEVEL_01.REL:0x172560, measured with the pinned compiler.
 * 780 of 812 bytes, 180 differing words, first at +0x00.
 * Recover the lifetime of the action flags, charge record and state pointer.
 */
typedef struct Part {
    char pad_00[5];
    unsigned char mode;
} Part;

typedef struct Player {
    char pad_00[0xD4];
    unsigned int action;
    char pad_D8[0x20];
    int id;
    char pad_FC[4];
    short animation;
    char pad_102[0x16E];
    float pose;
    char pad_274[0x6F8];
    float energy;
} Player;

typedef struct PlayerFlags {
    unsigned int low;
    int high;
} PlayerFlags;

typedef struct State {
    Player *owner;
    unsigned int part_count;
    int release_timer;
    float fade;
    float heat;
    unsigned char starting;
    unsigned char updated;
    unsigned char upgraded;
    char pad_17;
    Part *parts[0];
} State;

typedef struct Obj {
    char pad_00[0x30];
    float position[3];
    char pad_3C[9];
    unsigned char animation;
    unsigned char firing;
    char pad_47[0x11];
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
} Obj;

typedef struct GameMode {
    char pad_00[0x24];
    int mode;
} GameMode;

extern GameMode *D_001F3FAC;
extern Part *D_001F6398;
extern PlayerFlags func_03BC48(const Player *);
extern int func_024628(int slot, int player);
extern int func_024C98(int slot, int upgrade, int player);
extern int func_023CC8(char *player);
extern void func_172890(Obj *);
extern void func_08CD10(void *position, int color, float time);
extern void func_07CD28(Obj *, unsigned int animation, float blend,
                        int restart, int loop, float phase);
extern void func_097840(void *part);
extern void func_174B98(Obj *, int mode);

static __inline__ unsigned int action_mask(void)
{
    return D_001F3FAC->mode == 2 ? 0x2200 : 0x2000;
}

void func_172560(Obj *obj)
{
    State *state = obj->state;
    Player *player = state->owner;
    PlayerFlags player_flags;
    int *charge;

    state->updated = 1;
    player_flags = func_03BC48(player);
    charge = (int *)(func_024628(10, player->id) + 0x40);

    if (obj->firing == 1) {
        unsigned int action;

        obj->timer += 1.0f;
        action = state->owner->action;
        state->heat += 1.0f;
        if (state->heat > 0x1.6801d6p+6f)
            state->heat = 0x1.6801d6p+6f;

        if (obj->timer >= 15.0f) {
            obj->timer -= 15.0f;
            --*charge;
            func_172890(obj);
            func_08CD10(obj->position, (int)0xFF2299FFu, 15.0f);
        }

        if ((action & action_mask()) && *charge != 0 && !(state->owner->energy <= 0.0f)) {
            if (player->animation != 0x3E && player->pose == 0.0f)
                obj->animation = 9;
            return;
        }

        obj->animation = 0;
        obj->firing = 0;
        func_07CD28(obj, 0, 0.15f, 0, 1, 0.0f);
        state->fade = 0.0f;
        state->release_timer = 300;
    } else {
        Part *part;

        if ((player_flags.low & 0x20) && func_023CC8((char *)player) &&
            (state->owner->action & action_mask())) {
            unsigned int i;

            for (i = 0; i < state->part_count; ++i) {
                part = state->parts[i];
                if (part != 0) {
                    if (part == D_001F6398)
                        D_001F6398 = 0;
                    else
                        func_097840(part);
                }
                state->parts[i] = 0;
            }

            state->part_count = 0;
            state->release_timer = 0;
            state->starting = 1;
            obj->firing = 1;
            obj->animation = 9;
            func_07CD28(obj, 3, 0.15f, 0, 1, 0.0f);
        }

        part = state->parts[0];
        if (part != 0) {
            unsigned int mode = (obj->flags >> 5) & 1;

            if (part->mode != mode)
                func_174B98(obj, mode);
        }
    }

    if (func_024C98(10, 26, player->id))
        state->upgraded = 1;
}
