/* RAC5 role
 * Symbol: func_1816C0
 * Name: SetCallbackOwnerState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Changes the state of a level object that borrows the hero's
 *   callback, and releases its eight held objects when the round ends.
 * Evidence: Its case table has 7 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1816C0; one complete USA placement
 */

/* LEVEL_06.REL:0x1816C0 */
struct Vec {
    float x;
    float y;
    float z;
    float w;
};

struct Moby;

typedef int (*Callback)(struct Moby *moby, float amount, int a, int b, struct Vec *position, struct Vec *direction, struct Moby *owner);

struct Class {
    char pad00[0x20];
    Callback callback;
};

struct Vars {
    char pad00[0x10];
    struct Moby *held[8];
    char pad30[4];
    signed char choice;
    char pad35[0x73];
    float height;
    char padAC[0xC];
    int finished;
};

struct Moby {
    char pad00[0x10];
    struct Vec direction;
    char pad20[0x10];
    struct Vec position;
    struct Class *type;
    char pad44[1];
    unsigned char state;
    unsigned char phase;
    char pad47[0xD];
    struct Vars *vars;
    char pad58[0xC];
    int flags;
    char pad68[8];
    float timer;
};

struct Hero {
    char pad000[0x59C];
    struct Moby *body;
};

extern struct Moby *D_0022245C;
extern struct {
    Callback callback;
} D_001F7750;
extern struct {
    struct Moby *owner;
} D_001F7754;
extern struct Hero D_00221EC0;
extern int func_182698(struct Moby *moby, float amount, int a, int b, struct Vec *position, struct Vec *direction, struct Moby *owner);
extern void func_080C60(unsigned int value);
extern void func_0ACAF8(int value);
extern void func_076908(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_003970(int a, float value, int b);
extern void func_003998(int a, float value, int b);
extern void func_0039C8(int a, float value, int b);
extern void func_0039F0(int a, int b, float value);
extern void func_038640(int value);
extern void func_038698(int value);
extern void func_0385E8(int value);
extern void func_038CC0(int value);

void func_1816C0(struct Moby *moby, unsigned char state)
{
    struct Vars *vars = moby->vars;
    Callback callback;
    unsigned int i;

    switch (state) {
    case 0:
        break;
    case 1:
        D_001F7750.callback = D_0022245C->type->callback;
        D_0022245C->type->callback = func_182698;
        D_001F7754.owner = moby;
        moby->phase = 0;
        func_080C60(0);
        moby->flags &= ~0x800;
        func_0ACAF8(0);
        break;
    case 2:
        func_076908(moby, 0, 0.125f, 0, 1, 0.0f);
        moby->timer = 0.0f;
        break;
    case 3:
        func_076908(moby, 1, 0.125f, 0, 1, 0.0f);
        break;
    case 4:
        vars->choice = -1;
        moby->timer = 0.0f;
        if (moby->phase == 0) {
            moby->phase = 1;
        } else {
            moby->phase = 0;
        }
        break;
    case 5:
        if (vars->finished != 0) {
            moby->phase = 0;
        } else {
            moby->phase = 2;
            func_003970(1, 1.0f, 3);
            func_003998(1, 1.0f, 3);
            func_0039C8(1, 1.0f, 3);
            func_0039F0(1, 3, 1.0f);
            func_038640(1);
            func_038698(1);
            func_0385E8(1);
        }
        callback = 0;
        for (i = 0; i < 8; i++) {
            if (vars->held[i] != 0) {
                if (callback == 0) {
                    callback = vars->held[i]->type->callback;
                }
                callback(vars->held[i], 1000.0f, 0, 3, &moby->position, &moby->direction, moby);
                vars->held[i] = 0;
            }
        }
        moby->position.y = vars->height;
        moby->timer = 0.0f;
        D_001F7754.owner = 0;
        D_00221EC0.body->type->callback = D_001F7750.callback;
        break;
    case 6:
        func_038CC0(42);
        moby->timer = 0.0f;
        func_080C60(2);
        D_001F7754.owner = 0;
        D_0022245C->type->callback = D_001F7750.callback;
        break;
    }
    moby->state = state;
}
