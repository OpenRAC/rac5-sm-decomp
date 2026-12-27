/* RAC5 role
 * Symbol: func_15D390
 * Name: UpdateNearbyObjects
 * Kind: descriptive
 * Subsystem: Objects / Bounds
 * Confidence: high
 * Behavior: Checks entries in state one against the current position. Advances nearby
 *   targets by 1/25 second and releases the linked object for missing or distant
 *   targets.
 * Evidence: The squared distance must be less than the square of D_00233DC8.
 *   func_15D5A0 creates a missing link and func_07E7F0 removes it.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x15E6C0
 */
struct Tgt {
    int w00;
    float pos[3];
};

struct Link {
    char pad00[0x10];
    void *f10;
};

struct Ent {
    char pad00[0x4C];
    struct Tgt *f4C;
    char pad50[4];
    struct Link *f54;
    char pad58[0xC];
    unsigned int w64;
    char pad68[0x18];
};

struct Obj {
    char pad00[0xC];
    struct Ent *f0C;
    char pad10[0x20];
    int w30;
};

extern char D_003AAF10[];
extern float D_00233DC8;

extern void func_1D94C8(void *value);
extern char *func_0011D8(void);
extern void func_07E7F0(void *h, int flag);
extern void func_15D5A0(struct Ent *e, float step);

static __inline__ int InRange(struct Tgt *t, float *p, float r2)
{
    float *q;
    float dx;
    float dy;
    float dz;

    if (t == 0) {
        return 0;
    }
    q = t->pos;
    dx = p[0] - q[0];
    dy = p[1] - q[1];
    dz = p[2] - q[2];
    return dx * dx + dy * dy + dz * dz < r2;
}

void func_15D390(struct Obj *o)
{
    struct Ent *e;
    struct Ent *end;
    char *cur;
    float *pp;
    float r2;
    struct Link *l;

    func_1D94C8(D_003AAF10);
    cur = func_0011D8();
    if (cur != 0) {
        r2 = D_00233DC8 * D_00233DC8;
        pp = (float *)(cur + 0x30);
        e = o->f0C;
        end = e + o->w30;
        for (; e != end; e++) {
            if ((e->w64 & 7) == 1) {
                if (!InRange(e->f4C, pp, r2)) {
                    l = e->f54;
                    if (l->f10 != 0) {
                        func_07E7F0(l->f10, 0);
                        l->f10 = 0;
                    }
                } else {
                    func_15D5A0(e, (1.0f / 25.0f));
                }
            }
        }
    }
}
