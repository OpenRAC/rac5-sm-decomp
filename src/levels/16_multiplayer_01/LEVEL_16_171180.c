/* RAC5 role
 * Symbol: func_171180
 * Name: ActivateSentryTurretMP
 * Kind: descriptive
 * Subsystem: Moby / SentryTurretMP
 * Confidence: high
 * Behavior: Returns -1 when the check on the record's three id bytes
 *   succeeds. Relocates two offsets and returns 0 when either is missing.
 *   Clears the 0x38-byte effect block, links it to the object, starts pose
 *   entry 0, installs a callback and returns 1.
 * Evidence: The class callback table (config/levels/class_callbacks.tsv)
 *   names this function as the activate callback of SentryTurretMP.
 *   func_06FBD0 sets an entry's matrix and blends it into the pose.
 *   func_171A90 is stored as the callback at +0xDC. The purpose of the effect
 *   block needs its reader.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x171180; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x171180 */
extern void *memset(void *, int, unsigned int);

typedef struct Rec {
    int ofs;
    int ofs2;
    unsigned char b8;
    unsigned char b9;
    unsigned char bA;
} Rec;

typedef struct FxSub {
    unsigned short w0;
    unsigned char b2;
    char pad_03;
    struct Obj *owner;
} FxSub;

typedef struct Fx {
    char pad_00[8];
    FxSub sub;
    char pad_10[0x18];
    float f_28;
    char pad_2C[0xC];
} Fx;

typedef struct Cb {
    char pad_00[0xDC];
    void (*fn)(void *);
} Cb;

typedef struct Ent {
    char pad_00[0x28];
    float f_28;
} Ent;

typedef struct Tab {
    char pad_00[4];
    char *ents;
} Tab;

typedef struct Obj {
    char pad_00[0x40];
    Tab *tab;
    unsigned char sel;
    unsigned char b45;
    unsigned char b46;
    char pad_47[1];
    Cb *cb;
    char pad_4C[8];
    Rec *rec;
    Fx *fx;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xF];
    unsigned char b77;
    unsigned int flags2;
} Obj;

extern char *D_001B48A4;

extern int func_112A88(int a, int b, int c);
extern void func_06FBD0(Obj *o, float t, unsigned int idx);
extern void func_171A90(void *);

static __inline__ int Fix(int *p)
{
    if (*p == 0) {
        return 0;
    }
    *p = (int)D_001B48A4 + *p;
    return 1;
}

static __inline__ int FixChecked(int *p)
{
    int t;

    if (*p == 0) {
        return 0;
    }
    t = (int)D_001B48A4 + *p;
    if (*(int *)(t + 0x40) == 0) {
        *p = 0;
        return 0;
    }
    *p = t;
    return 1;
}

int func_171180(Obj *o)
{
    Rec *r;
    Fx *fx;
    FxSub *sub;

    r = o->rec;
    fx = o->fx;
    if (func_112A88(r->b8, r->b9, r->bA) != 0) {
        return -1;
    }
    if (Fix(&r->ofs) == 0) {
        return 0;
    }
    if (FixChecked(&r->ofs2) == 0) {
        return 0;
    }
    memset(fx, 0, 0x38);
    fx->f_28 = 50.0f;
    o->b77 = 0x20;
    sub = &fx->sub;
    o->b46 = 0;
    sub->b2 = 2;
    sub->owner = o;
    sub->w0 = 0xFFFF;
    func_06FBD0(o, 0.0f, 0);
    o->flags |= 0x800;
    o->b45 = 0;
    o->cb->fn = func_171A90;
    ((Ent *)(o->tab->ents + o->sel * 0x34))->f_28 = 0.3f;
    o->flags2 = (o->flags2 & 0xFFF0FFFF) | 0x20000;
    return 1;
}
