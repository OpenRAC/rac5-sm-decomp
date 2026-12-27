/* RAC5 role
 * Symbol: func_1662E8
 * Name: Flamethrower_Update
 * Kind: descriptive
 * Subsystem: Weapons / Flamethrower
 * Confidence: high
 * Behavior: Per-frame update of the flamethrower. While it fires it adds a
 *   frame to its timer and to a heat value limited to about 75, uses one unit
 *   of ammunition every 12 frames, updates the flame through func_166618 and
 *   colours its surroundings; when fire is released, the ammunition is 0 or
 *   the player has no health left it goes back to the idle animation and sets
 *   a 250 frame release time. While idle, a press of fire that func_022C60
 *   accepts frees the old flame particles and starts firing. At the end it
 *   notes whether upgrade 26 of gadget 10 is owned.
 * Evidence: Installed as the Flamethrower::update callback. func_0235C0 is
 *   the accepted gadget record getter, and the particle release is the code of
 *   the accepted Flamethrower deactivation. Control scheme 2 accepts a second
 *   fire button (mask 0x2200 instead of 0x2000). The names heat, fade and
 *   upgraded follow the use of the values only.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x167628
 */

/* LEVEL_05.REL:0x167628 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad_00[5];
    unsigned char mode_05;
} Part;

typedef struct {
    char pad_00[0xD4];
    int buttons_D4;
    char pad_D8[0x20];
    int id_F8;
    char pad_FC[4];
    short action_100;
    char pad_102[0x16E];
    float pose_270;
    char pad_274[0x6F8];
    float health_96C;
} Player;

typedef struct {
    unsigned int low;
    unsigned int high;
} PlayerFlags;

typedef struct {
    Player *player_00;
    unsigned int count_04;
    int release_08;
    float fade_0C;
    float heat_10;
    unsigned char started_14;
    unsigned char updated_15;
    unsigned char upgraded_16;
    char pad_17;
    Part *parts_18[1];
} State;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[9];
    unsigned char animation_45;
    unsigned char firing_46;
    char pad_47[0x11];
    State *state_58;
    char pad_5C[8];
    int flags_64;
    char pad_68[8];
    float timer_70;
} Weapon;

typedef struct {
    char pad_00[0x40];
    int ammo_40;
} Item;

typedef struct {
    char pad_00[0x24];
    int scheme_24;
} Settings;

extern Settings *D_001E332C;
extern Part *D_001E5718;

extern PlayerFlags func_0398D8(Player *p);
extern Item *func_0235C0(int item, int player);
extern int func_023C30(int item, int upgrade, int player);
extern int func_022C60(Player *p);
extern void func_166618(Weapon *o);
extern void func_08A408(Vec3 *position, unsigned int color, float time);
extern void func_07A398(Weapon *o, int animation, int a, int b, float blend, float phase);
extern void func_094EA0(Part *part);
extern void func_168920(Weapon *o, int mode);

/* Buttons that count as fire: control scheme 2 adds a second one. */
#define FIRE_PRESSED(buttons) (D_001E332C->scheme_24 == 2 ? (buttons) & 0x2200 : (buttons) & 0x2000)

/* Frees one flame particle and empties its slot. */
#define FREE_PART(slot)                    \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 2 of 205 words differ */ \
        if ((slot) != 0) {                 \
            if ((slot) == D_001E5718) {    \
                D_001E5718 = 0;            \
            } else {                       \
                func_094EA0(slot);         \
            }                              \
        }                                  \
        (slot) = 0;                        \
    } while (0)

static __inline__ void CheckUpgrade(State *state, Player *player)
{
    if (func_023C30(10, 26, player->id_F8)) {
        state->upgraded_16 = 1;
    }
}

void func_1662E8(Weapon *o)
{
    State *state = o->state_58;
    Player *player = state->player_00;
    PlayerFlags flags;
    Item *item;

    flags = (state->updated_15 = 1, func_0398D8(player));
    item = func_0235C0(10, player->id_F8);
    if (o->firing_46 == 1) {
        int buttons = state->player_00->buttons_D4;

        o->timer_70 += 1.0f;
        state->heat_10 += 1.0f;
        if (state->heat_10 > (90.00179290771484f / STEP)) {
            state->heat_10 = (90.00179290771484f / STEP);
        }
        if (o->timer_70 >= 12.0f) {
            o->timer_70 -= 12.0f;
            item->ammo_40--;
        }
        func_166618(o);
        func_08A408(&o->pos_30, 0xFF2299FF, 15.0f);
        if (!FIRE_PRESSED(buttons) || item->ammo_40 == 0 || state->player_00->health_96C <= 0.0f) {
            o->animation_45 = 0;
            o->firing_46 = 0;
            func_07A398(o, 0, 0, 1, 0.15f, 0.0f);
            state->fade_0C = 0.0f;
            state->release_08 = 250;
            CheckUpgrade(state, player);
        } else if (player->action_100 != 0x3E && player->pose_270 == 0.0f) {
            o->animation_45 = 9;
        }
    } else {
        if ((flags.low & 0x20) && func_022C60(player)) {
            int buttons = state->player_00->buttons_D4;

            if (FIRE_PRESSED(buttons)) {
                unsigned int i;

                for (i = 0; i < state->count_04; i++) {
                    FREE_PART(state->parts_18[i]);
                }
                state->count_04 = 0;
                state->release_08 = 0;
                state->started_14 = 1;
                o->firing_46 = 1;
                o->animation_45 = 9;
                func_07A398(o, 3, 0, 1, 0.15f, 0.0f);
            }
        }
        if (state->parts_18[0] != 0 && state->parts_18[0]->mode_05 != (((unsigned int)o->flags_64 >> 5) & 1)) {
            func_168920(o, (o->flags_64 >> 5) & 1);
        }
        CheckUpgrade(state, player);
    }
}
