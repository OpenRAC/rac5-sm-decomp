/* RAC5 role
 * Symbol: func_18A2E0
 * Name: Lvl05PortalActivate
 * Kind: descriptive
 * Subsystem: Level 05 / Portal
 * Confidence: medium
 * Behavior: Turns the two record links of the portal from offsets into
 *   addresses, or into null when the linked record is not active. When the
 *   second link resolves it requests an action through func_1627D0 and stores
 *   the returned byte, otherwise it stores 0xFF. It starts three effect
 *   records from fixed tables and clears a counter. The function returns -1
 *   when the portal is marked locked and flag 6 is not set, and 1 otherwise.
 * Evidence: The body is the activate callback of the Lvl05Portal class.
 *   func_0263C0 tests one bit of a flag table by index and func_106E98
 *   initializes an effect record with its partner data. A point ahead of the
 *   object is also computed into a local that this body does not read.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x18A2E0; one complete USA placement
 */

/* LEVEL_05.REL:0x18A2E0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x40];
    int active;
} Target;

typedef struct {
    int first;
    int second;
    unsigned char locked;
} Link;

typedef struct {
    char effects[3][0x20];
    int count;
    unsigned char action;
} State;

typedef struct {
    char pad_00[0x10];
    float right[4];
    float up[4];
    Vec3 pos;
    char pad_3C[0x18];
    Link *link;
    State *state;
} Obj;

typedef struct {
    char pad_00[4];
    float scale;
} Shape;

extern char *D_001F5E14;
extern void *D_001F7824;
extern Shape D_001F7828;
extern void *D_001F785C;
extern Shape D_001F7860;
extern void *D_001F7894;
extern Shape D_001F7898;

extern int func_1627D0(int owner, Obj *o, int state, Vec3 *pos, float *up, void (*callback)(Obj *o, unsigned char state), int arg);
extern void func_18AA48(Obj *o, unsigned char state);
extern void func_106E98(void *rec, void *a1, void *partner, void *a3);
extern unsigned char func_0263C0(unsigned int index);

static __inline__ void Relocate(int *ref)
{
    Target *t;

    if (*ref != 0) {
        t = (Target *)(D_001F5E14 + *ref);
        if (t->active == 0) {
            *ref = 0;
        } else {
            *ref = (int)t;
        }
    }
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

int func_18A2E0(Obj *o)
{
    Link *link;
    State *state;
    Vec3 tip;

    link = o->link;
    state = o->state;
    Relocate(&link->first);
    Relocate(&link->second);
    if (link->second != 0) {
        state->action = func_1627D0(link->second, o, 0, &o->pos, o->up, func_18AA48, 0);
    } else {
        state->action = 0xFF;
    }
    AddScaled(&tip, &o->pos, (const Vec3 *)o->right, D_001F7860.scale);
    func_106E98(state->effects[0], D_001F7824, &D_001F7828, o);
    func_106E98(state->effects[1], D_001F785C, &D_001F7860, o);
    func_106E98(state->effects[2], D_001F7894, &D_001F7898, o);
    state->count = 0;
    if (link->locked != 0 && func_0263C0(6) == 0) {
        return -1;
    }
    return 1;
}
