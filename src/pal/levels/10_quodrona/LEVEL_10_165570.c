/* RAC5 role
 * Symbol: func_165570
 * Name: InitJointTracking
 * Kind: descriptive
 * Subsystem: Level initializers
 * Confidence: medium
 * Behavior: Clears the working state and selects either fixed flags or a joint update
 *   callback. Starts the counter at 75 and sets the mode field to two.
 * Evidence: Failure to obtain storage from func_169160 aborts setup. The installed
 *   func_167C70 reads joint 40.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1668A8
 */
struct Cfg {
    char pad0[0x34];
    int f34;
};

struct Link {
    char pad0[0xDC];
    void (*fDC)(void *);
};

struct State {
    char pad0[0x100];
    int f100;
    char pad104[4];
    float f108;
};

struct Obj {
    char pad0[0x48];
    struct Link *f48;
    char pad4C[8];
    struct Cfg *f54;
    struct State *f58;
    char pad5C[8];
    unsigned int f64;
    char pad68[0x10];
    unsigned int f78;
};

extern void *memset(void *p, int c, unsigned int n);
extern int func_169160(void);
extern void func_167C70(void *);

int func_165570(struct Obj *o)
{
    struct State *s = o->f58;
    struct Cfg *c = o->f54;

    memset(s, 0, 0x118);
    if (c->f34 != 0) {
        o->f64 |= 0xC30;
    } else {
        s->f100 = func_169160();
        if (s->f100 == 0)
            return 0;
        o->f48->fDC = func_167C70;
    }
    s->f108 = 75.0f;
    o->f78 = (o->f78 & 0xFFF0FFFFu) | 0x20000u;
    return 1;
}
