/* RAC5 role
 * Symbol: func_1495C8
 * Name: BeeMineGlove::update
 * Kind: recovered
 * Subsystem: Weapons / Bee Mine Glove
 * Confidence: high
 * Behavior: Per-frame update of the Bee Mine Glove; the argument is the time
 *   step. It counts down the throw delay and sets the thrown flag of the
 *   object when the delay ends, or a little earlier when fire is held and the
 *   player is not in action 1 or 0x1E. It then counts down the reload time.
 *   When that is zero, ammunition is left and the fire button is held, it
 *   looks for a landing point and, on a new press in state 0 or 5, starts the
 *   throw.
 * Evidence: The class table of the module names this function as the update
 *   callback of BeeMineGlove. func_06BF60 finds the landing point with the
 *   settings D_003A7340, func_149B40 stores that point, uses one round of
 *   gadget 6 and sets both timers, and func_024128 reads the ammunition. The
 *   button mask depends on the control layout in D_002082AC.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1495C8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1495C8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned int held;
    unsigned int changed;
} Pair;

typedef struct Matrix Matrix;

typedef struct {
    char pad000[0xD4];
    unsigned int pressed;
    char pad0D8[0x20];
    int index;
} Player;

typedef struct {
    Vec3 normal;
    short part;
    short flags;
    void *object;
    int kind;
    char pad18[0x10];
} Contact;

typedef struct {
    Player *player;
    Vec3 landing;
    int kind;
    float reload;
    float delay;
    Contact contact;
    char pad44;
    unsigned char found;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    unsigned char thrown;
    char pad47[0x11];
    State *data;
} Object;

typedef struct {
    Vec3 offset;
    float drop;
    float gravity;
    float speed;
} Throw;

typedef struct {
    char pad00[0x24];
    int layout;
} Settings;

extern Settings *D_002082AC;
extern Throw D_003A7340;

extern int func_024BF0(int gadget, int index);
extern Pair func_03C1B8(Player *player);
extern void func_03A570(void *object, int enable);
extern int func_03B688(void *player);
extern int func_07EC38(Object *o, int slot);
extern int func_024128(Player *player);
extern Matrix *func_03B940(Player *player);
extern int func_06B888(Player *player);
extern int func_06BF60(Object *o, Matrix *basis, int straight, Vec3 *out, Contact *contact, Throw *settings, unsigned int key, int flags);
extern void func_149B40(Object *o, Vec3 *landing);

void func_1495C8(Object *o, float step)
{
    State *state = o->data;
    Player *player = state->player;
    Pair buttons;

    buttons = (func_024BF0(6, player->index), func_03C1B8(player));
    func_03A570(player, 0);
    if (state->delay != 0.0f) {
        int action;

        state->delay -= step;
        action = func_03B688(player);
        if (state->delay <= 0.0f || ((buttons.held & 0x20) && action != 0x1E && action != 1 && state->delay <= 0.10000193119049072f)) {
            state->delay = 0.0f;
            o->thrown = 1;
        }
    }
    state->reload -= step;
    if (state->reload < 0.0f)
        state->reload = 0.0f;
    if (state->kind == 4 && func_07EC38(o, 0))
        o->state = 0;
    if (state->reload == 0.0f && func_024128(player) && (buttons.held & 0x20)) {
        Matrix *basis = func_03B940(player);

        state->found = func_06BF60(o, basis, func_06B888(player), &state->landing, &state->contact, &D_003A7340, 0, 0);
        if (state->found && (o->state == 0 || o->state == 5)) {
            unsigned int pressed = player->pressed;

            if (D_002082AC->layout == 2 ? pressed & 0x2200 : pressed & 0x2000)
                func_149B40(o, &state->landing);
        }
    }
}
