/* RAC5 role
 * Symbol: func_17B310
 * Name: EnemyRamTorso::activate
 * Kind: recovered
 * Subsystem: Enemies / Ram torso
 * Confidence: high
 * Behavior: Activates the ram torso of a robot. It clears the record and
 *   resolves the stored offset of the legs; without legs, or for a kind of 3
 *   and more, it returns 0. Otherwise it resets the helper records, starts
 *   animation 0, attaches itself to the legs, takes the next part number of
 *   the legs and installs the draw and the pose handler. It sets a value to
 *   20, writes 2 into a four-bit field of the flags and returns 1.
 * Evidence: The class table of the module names this function as the
 *   activate callback of EnemyRamTorso. func_1D4D88 enters the object in the
 *   part list of the legs with the handler table D_003B0650, func_17BAF8 draws
 *   the health bar and the flames, and func_17BAA8 updates the wobble. The
 *   meaning of the value 20 is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17B310; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x17B310 */
typedef struct Sub {
    int a;
    int b;
    int c;
} Sub;

typedef struct Owner {
    char pad00[0x4A];
    unsigned char next;
} Owner;

typedef struct Target {
    char pad00[0x58];
    Owner *owner;
} Target;

typedef struct Slot {
    Target *target;
    int kind;
} Slot;

typedef struct Handlers {
    char pad00[0xDC];
    void (*h1)(void *object);
    void (*h2)(void *actor);
} Handlers;

typedef struct Obj {
    char pad_00[0x48];
    Handlers *handlers;
    char pad_4C[8];
    Slot *slot;
    char *rec;
    char pad_5C[0x78 - 0x5C];
    unsigned int flags78;
} Obj;

extern void *memset(void *, int, unsigned int);
extern int D_002201B4;
extern char D_003B0650[];
extern void func_1F0B30(char *object);
extern void func_1E7598(char *record);
extern float func_080088(void *o, unsigned int idx);
extern void func_1D4D88(void *a0, void *a1, void *a2, int a3);
extern void func_17BAF8(void *object);
extern void func_17BAA8(void *actor);

static __inline__ int Resolve(Slot *slot)
{
    Target *target;

    if (slot->target == 0)
        return 0;
    target = (Target *)(D_002201B4 + (int)slot->target);
    if (*(int *)((char *)target + 0x40) == 0) {
        slot->target = 0;
        return 0;
    }
    slot->target = target;
    return 1;
}

int func_17B310(Obj *o)
{
    char *rec = o->rec;
    Slot *slot;
    char *sub;
    Sub *z;
    unsigned char idx;
    Owner *owner;

    memset(rec, 0, 0x11C);
    slot = o->slot;
    if (!Resolve(slot))
        return 0;
    if (slot->kind >= 3)
        return 0;
    func_1F0B30(rec + 0x90);
    sub = rec + 0xA8;
    z = (Sub *)(rec + 0x9C);
    z->a = 0;
    z->b = 0;
    z->c = 0;
    func_1E7598(sub);
    rec[0x8B] = 0;
    func_080088(o, 0);
    func_1D4D88(slot->target, o, D_003B0650, 0);
    owner = slot->target->owner;
    idx = owner->next;
    owner->next = idx + 1;
    rec[0x11A] = idx;
    o->handlers->h1 = func_17BAF8;
    o->handlers->h2 = func_17BAA8;
    *(float *)(rec + 0x110) = 20.0f;
    o->flags78 = (o->flags78 & 0xFFF0FFFF) | 0x20000;
    func_1E7598(sub);
    return 1;
}
