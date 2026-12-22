/* RAC5 role
 * Symbol: func_16C088
 * Name: UpdateClankBotController
 * Kind: descriptive
 * Subsystem: Gadgets / Clank bot controller
 * Confidence: high
 * Behavior: Checks whether the player is in the bot command mode, marks the
 *   controller engaged on entry and calls func_16BFD8 when the mode ends or
 *   when the given position is inside the forbidden volume. While engaged it
 *   updates the controller, the marker of each active bot of the two, and then
 *   collects up to eight candidate entries and passes them to the sorting,
 *   drawing and selection functions.
 * Evidence: It is the update callback of class ClankBotController;
 *   func_08B060 tests a point against the volume at 0x100 of the state, and
 *   func_16C4C0 fills an array of 44-byte entries and returns their count. The
 *   exact work of func_16C670, func_16C990 and func_16E210 is unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16C088; one complete USA placement
 */

/* LEVEL_02.REL:0x16C088 */
typedef struct {
    float x, y, z, w;
} Vector;

typedef struct {
    char pad[0x100];
    void *area;
    char gap[6];
    unsigned char active[2];
} State;

typedef struct {
    char pad[0x46];
    unsigned char engaged;
    char gap[0xd];
    State *state;
} Object;

typedef struct {
    char pad[0x24];
    unsigned int type;
} Class;

typedef struct {
    char pad[0x40];
    Class *class_data;
} PlayerObject;

typedef struct {
    char pad[0x100];
    short mode;
    char gap[0x49a];
    PlayerObject *target;
} Player;

typedef struct {
    void *object;
    char data[0x28];
} WorkEntry;

extern Player D_0024C650;
extern void func_01AC80(Vector *out);
extern int func_08B060(void *area, Vector *position);
extern void func_16BFD8(Object *object);
extern void func_16BB18(Object *object);
extern void func_16C270(Object *object);
extern void func_16E178(Object *object, int index);
extern void func_16E6C0(int state, int index);
extern unsigned int func_16C4C0(State *state, WorkEntry *entries, float elapsed, unsigned char *flags);
extern void func_16E1E8(Object *object);
extern void func_16C670(WorkEntry *entries, unsigned int count);
extern void func_16C990(WorkEntry *entries, unsigned int count);
extern void func_16E210(WorkEntry *entries, unsigned int count);

void func_16C088(Object *object, float elapsed)
{
    State *state;
    Vector position;
    WorkEntry entries[8];
    unsigned char flags;
    unsigned int count;
    unsigned int i;
    int active = 0;

    if (D_0024C650.mode == 0x21 ||
        ((D_0024C650.mode == 0x2A || D_0024C650.mode == 0x2F) &&
         D_0024C650.target->class_data->type == 0x9B5CFBD6u))
        active = 1;

    if (object->engaged != 0) {
        if (!active) {
            func_16BFD8(object);
            return;
        }
    } else {
        if (!active)
            return;
        object->engaged = 1;
    }

    state = object->state;
    if (state->area != 0) {
        func_01AC80(&position);
        if (func_08B060(state->area, &position)) {
            func_16BFD8(object);
            return;
        }
    }
    func_16BB18(object);
    func_16C270(object);
    flags = 0;
    for (i = 0; i < 2; i++) {
        if (state->active[i] != 0) {
            func_16E178(object, i);
            func_16E6C0((int)state, i);
        }
    }
    count = func_16C4C0(state, entries, elapsed, &flags);
    if (count != 0) {
        func_16E1E8(object);
        func_16C670(entries, count);
        func_16C990(entries, count);
        func_16E210(entries, count);
    }
}
