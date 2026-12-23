/* RAC5 role
 * Symbol: func_12A0A0
 * Name: UpdateBeeMineGlove
 * Kind: descriptive
 * Subsystem: Gadgets / Bee Mine Glove
 * Confidence: high
 * Behavior: Runs one frame of the glove. The cooldown and the reload timer
 *   go down by the time step; the end of the cooldown sets the firing flag, a
 *   little earlier when the player flags allow it and the player is not in
 *   action 1 or 30. When the reload timer is at zero and the player may fire,
 *   the throw is tested and its result kept, and a hit with the fire button
 *   down starts the throw.
 * Evidence: The function is the update slot of the class BeeMineGlove.
 *   func_021710 is called for item 6, func_05C8A8 computes the throw target
 *   and func_12A618 takes one round and starts the throw. Control scheme 2
 *   adds a second fire button; the meaning of the two action numbers is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x12A0A0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x12A0A0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x40];
} Matrix;

typedef struct {
    char pad_00[0x24];
} Throw;

typedef struct {
    char pad_00[0xD4];
    int buttons;
    char pad_D8[0x20];
    int id;
} Player;

typedef struct {
    unsigned int low;
    unsigned int high;
} PlayerFlags;

typedef struct {
    Player *player;
    Vec3 target;
    int mode_10;
    float reload;
    float cooldown;
    char contact[0x29];
    unsigned char hit;
} State;

typedef struct {
    char pad_00[0x45];
    unsigned char animation;
    unsigned char firing;
    char pad_47[0x11];
    State *state;
} Object;

typedef struct {
    char pad_00[0x24];
    int scheme;
} Settings;

typedef struct {
    char pad_00[0x54];
} Item;

extern "C" {
extern Settings *D_001A2F34;
extern const Throw D_002E2EC8;

extern Item *func_021710(int item, int player);
extern PlayerFlags func_0364D0(Player *player);
extern void func_034C80(void *player, int enable);
extern int func_035B68(Player *player);
extern int func_06F218(void *object, int flag);
extern int func_020C88(Player *player);
extern Matrix *func_035D20(Player *player);
extern int func_05C148(Player *player);
extern int func_05C8A8(Object *object, const Matrix *basis, int straight, Vec3 *out, void *contact, const Throw *settings, int key, int unused);
extern void func_12A618(Object *object, Vec3 *target);

void func_12A0A0(Object *object, float dt);
}

/* Buttons that count as fire: control scheme 2 adds a second one. */
#define FIRE_PRESSED(buttons) (D_001A2F34->scheme == 2 ? (buttons) & 0x2200 : (buttons) & 0x2000)

void func_12A0A0(Object *object, float dt)
{
    State *state = object->state;
    Player *player = state->player;

    func_021710(6, player->id);
    PlayerFlags flags = func_0364D0(player);
    func_034C80(player, 0);
    if (state->cooldown != 0.0f) {
        int action;

        state->cooldown -= dt;
        action = func_035B68(player);
        if (state->cooldown <= 0.0f || ((flags.low & 0x20) && action != 30 && action != 1 && state->cooldown <= 0.05000096559524536f)) {
            state->cooldown = 0.0f;
            object->firing = 1;
        }
    }
    state->reload -= dt;
    if (state->reload < 0.0f)
        state->reload = 0.0f;
    if (state->mode_10 == 4 && func_06F218(object, 0))
        object->animation = 0;
    if (state->reload == 0.0f && func_020C88(player) && (flags.low & 0x20)) {
        Matrix *basis = func_035D20(player);

        state->hit = func_05C8A8(object, basis, func_05C148(player), &state->target, state->contact, &D_002E2EC8, 0, 0);
        if (state->hit && (object->animation == 0 || object->animation == 5)) {
            int buttons = player->buttons;

            if (FIRE_PRESSED(buttons))
                func_12A618(object, &state->target);
        }
    }
}
