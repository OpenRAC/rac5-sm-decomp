/* USA LEVEL_02.REL 0x16C088, 420-byte candidate.
 * gnu-ee-trial-divpad / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 428 bytes, 98 differing words, first at +0xC.
 * The entry condition and saved-register allocation diverge. The
 * measured eight-entry work area reproduces the frame size.
 * To reopen, recover the exact helper contracts and active-mode gates,
 * then compare the controller callback and its work-entry writer.
 */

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
extern unsigned int func_16C4C0(State *state, WorkEntry *entries, unsigned char *flags, float elapsed);
extern void func_16E1E8(void);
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
    int i;
    int active = 0;
    short mode = D_0024C650.mode;

    if (mode == 0x21 || mode == 0x2a || mode == 0x2f)
        active = D_0024C650.target->class_data->type == 0x9b5cfbd6u;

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
    count = func_16C4C0(state, entries, &flags, elapsed);
    if (count != 0) {
        func_16E1E8();
        func_16C670(entries, count);
        func_16C990(entries, count);
        func_16E210(entries, count);
    }
}
