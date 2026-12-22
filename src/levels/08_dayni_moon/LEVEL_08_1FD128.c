/* RAC5 role
 * Symbol: func_1FD128
 * Name: SpawnObjectInArea
 * Kind: inferred
 * Subsystem: Actors / Spawn
 * Confidence: medium
 * Behavior: Finds the set with class id 0x33948147 and creates an object
 *   from it at the given transform. The new position is pushed out of the
 *   owner's boxes, the object is appended to the owner's list, and its link
 *   record receives the owner and the extra argument. If the object lies
 *   within one horizontal unit of any position in the owner's two lists, its
 *   height is raised by 0.086. Returns the object.
 * Evidence: func_0844E0 creates the object from the set, func_1FACE0 moves
 *   the point out of child boxes, and func_1FAC58 stores the object in the
 *   owner's slot array and increments the count. LEVEL_04 0x1E6EC8 and
 *   0x1E75B8 call it for a timed effect; what the two lists hold is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1FD128; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1FD128 */
typedef unsigned char u8;

typedef struct {
    char pad0[0x24];
    int tag;
    char pad28[0x1C];
} Slot;

typedef struct {
    char pad0[0x34];
    Slot *slots;
    unsigned int count;
} Table;

typedef struct Obj Obj;

typedef struct {
    char pad0[8];
    Obj *owner;
    void *arg;
} Link;

typedef struct {
    char pad0[0x30];
    float x;
    float y;
    float z;
} Pos;

struct Obj {
    char pad0[0x30];
    float x;
    float y;
    float z;
    char pad3C[0x1C];
    Link *link;
};

typedef struct {
    char pad0[0x48];
    u8 n1;
    u8 n2;
} Info;

typedef struct {
    char pad0[0x40];
    Pos *near1[4];
    Pos *near2[4];
} List;

typedef struct {
    char pad0[0x54];
    List *list;
    Info *info;
} Owner;

extern Table *D_0024FC50;
extern Obj *func_0844E0(Slot *s, int tag, void *a, int b);
extern void func_1FACE0(Owner *o, float *p);
extern void func_1FAC58(char *object, int value);

static __inline__ Slot *FindSlot(int key)
{
    Table *t = D_0024FC50;
    unsigned int i;

    for (i = 0; i < t->count; i++) {
        if (t->slots[i].tag == key)
            return &t->slots[i];
    }
    return 0;
}

static __inline__ float Dist2(float *p, Pos *o)
{
    float dx = p[0] - o->x;
    float dz = p[2] - o->z;

    return dx * dx + dz * dz;
}

static __inline__ Obj *Create(int key, void *a, int b)
{
    Slot *found = FindSlot(key);

    if (found == 0)
        return 0;
    return func_0844E0(found, key, a, b);
}

Obj *func_1FD128(void *a, void *b, Owner *c)
{
    Obj *obj;
    float *p;
    Link *link;
    unsigned int j;
    unsigned int k;
    unsigned int n;
    unsigned int m;

    obj = Create(0x33948147, a, 255);
    p = &obj->x;
    func_1FACE0(c, p);
    func_1FAC58((char *)c, (int)obj);
    link = obj->link;
    link->arg = b;
    link->owner = (Obj *)c;
    n = c->info->n1;
    for (j = 0; j < n; j++) {
        Pos *o = c->list->near1[j];
        if (Dist2(p, o) <= 1.0f) {
            p[1] = p[1] + 0.086f;
            return obj;
        }
    }
    m = c->info->n2;
    for (k = 0; k < m; k++) {
        Pos *o = c->list->near2[k];
        if (Dist2(p, o) <= 1.0f) {
            p[1] = p[1] + 0.086f;
            return obj;
        }
    }
    return obj;
}
