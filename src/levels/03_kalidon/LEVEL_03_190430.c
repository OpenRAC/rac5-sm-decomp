/* RAC5 role
 * Symbol: func_190430
 * Name: Lvl3Platform_activate
 * Kind: inferred
 * Subsystem: Level objects / Platform
 * Confidence: high
 * Behavior: Prepares the platform when its object is activated. It turns the
 *   stored offsets of its linked objects into pointers and returns 0 when the
 *   last one has no model. Two saved progress flags select its state: passed,
 *   lowered or untouched. In the first two states the platform is hidden, its
 *   anchor is moved to a fixed height and dependent objects are flagged.
 *   Otherwise the platform is registered in the collision grid. It also sets
 *   its speed from a global value and returns 1.
 * Evidence: The class callback table lists this function as
 *   Lvl3Platform::activate. func_0272E8 tests a bit of saved progress,
 *   func_081B70 gives the bounds and func_0951A0 files the node in the grid.
 *   D_0021F414 is the base added to every stored offset. The meaning of each
 *   linked object is inferred only from its use.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x190430; one complete USA placement
 */

/* LEVEL_03.REL:0x190430 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Part {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0xC];
    float speed;
    char pad28[0xC];
} Part;

typedef struct Model {
    char pad00[4];
    Part *parts;
    char pad08[0x1C];
    unsigned int hash;
    char pad28[0x17];
    unsigned char kind;
    char pad40[2];
    unsigned short users;
} Model;

typedef struct Object Object;

typedef struct GridNode {
    struct GridNode *next;
    char pad04[0xA];
    unsigned char kind;
    unsigned char grid;
    Object *owner;
    struct GridNode **link;
} GridNode;

typedef struct Panel {
    char pad00[0x61];
    unsigned char flags;
} Panel;

typedef struct Setup {
    char *panel;
    Object *lower;
    Object *upper;
    char *link0C;
    char *link10;
    char *link14;
    int timer;
    char pad1C[0x20];
    Object *anchor;
    char *link40;
    char pad44;
    unsigned char active;
    char pad46[2];
    float speed;
    char pad4C[2];
    unsigned char started;
    char pad4F;
    Object *covers[1];
    Object *lamps[2];
    Object *doors[2];
    Object *guards[2];
    Object *marks[4];
    Object *effects[4];
    char pad8C[0x60];
    Object *crew[20];
    Object *link13C;
    char *link140;
    char pad144[8];
    Object *exit;
} Setup;

struct Object {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[0xE];
    Setup *setup;
    GridNode *state;
    char pad5C[8];
    int flags;
};

typedef struct Grid {
    char pad00[0x68];
} Grid;

typedef struct SaveData {
    char pad00[0x10513];
    unsigned char platform_down;
} SaveData;

extern unsigned char D_0020E7EC;
extern SaveData *D_0020C62C;
extern char *D_0021F414;
extern float D_0022138C;
extern float D_00221394;
extern unsigned int D_00221420;
extern Grid D_0024A578[];
extern int D_003B1DBC;

extern int func_0272E8(int index, unsigned char mask);
extern void func_027360(int index, unsigned char set, unsigned char clear);
extern int func_081B70(Vec4 *low, Vec4 *high, Object *o);
extern void func_0951A0(Grid *grid, GridNode *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_18D070(Object *o, Vec3 *out);
extern void func_197308(Object *o);

static __inline__ int ResolveObject(Object **slot)
{
    unsigned int offset = (unsigned int)*slot;
    Object *o;

    if (offset == 0)
        return 0;
    o = (Object *)(D_0021F414 + offset);
    if (o->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = o;
    return 1;
}

static __inline__ int Resolve(char **slot)
{
    unsigned int offset = (unsigned int)*slot;

    if (offset == 0)
        return 0;
    *slot = D_0021F414 + offset;
    return 1;
}

static __inline__ void Hide(Object *o)
{
    if ((o->flags & 6) == 0 && o->model != 0)
        o->model->users++;
    o->flags = (o->flags & ~6) | 2;
}

static __inline__ void Copy(Vec3 *to, Vec3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ unsigned int CollisionFlags(Object *o)
{
    Part *part = &o->model->parts[o->part];
    unsigned int base = o->flags & 0x1420;
    unsigned int flags = base | 1;

    if (part->w0C != 0)
        flags = base | 0x81;
    if (part->w10 != 0)
        flags |= 0x100;
    if (part->w14 != 0)
        flags |= 0x200;
    if (o->model->kind == 1)
        flags |= 0x800;
    if (((unsigned int)o->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsWide(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InitNode(GridNode *node, Object *owner)
{
    node->kind = 2;
    node->owner = owner;
    node->link = 0;
    node->next = 0;
}

static __inline__ void Register(GridNode *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_081B70(&low, &high, node->owner)) {
        int wide = IsWide(&low, &high);

        node->grid = wide;
        func_0951A0(&D_0024A578[wide], node, &low, &high, flags);
    }
}

int func_190430(Object *o)
{
    Setup *setup = o->setup;
    GridNode *node = o->state;
    int moved;
    int solid;
    int passed;
    int lowered;
    unsigned int i;

    if (D_0020E7EC && func_0272E8(2, 1))
        func_027360(2, 0, 0xFF);
    if (D_003B1DBC == 0)
        D_003B1DBC = 0;
    ResolveObject(&setup->lower);
    ResolveObject(&setup->upper);
    ResolveObject(&setup->anchor);
    setup->anchor->flags |= 0x20;
    ResolveObject(&setup->link13C);
    if (!ResolveObject(&setup->exit))
        return 0;
    moved = 0;
    solid = 1;
    passed = 0;
    lowered = 0;
    if (func_0272E8(2, 2)) {
        passed = 1;
        setup->active = 1;
        moved = 1;
        solid = 0;
        setup->anchor->pos.y = 10.0f;
        setup->anchor->flags &= ~0x20;
        Hide(o);
        o->flags |= 0x30;
    } else if (D_0020C62C->platform_down && func_0272E8(2, 1)) {
        o->mode = 9;
        moved = 1;
        solid = 0;
        lowered = 1;
        setup->anchor->pos.y = -92.0f;
        Hide(o);
        o->flags |= 0x20;
    }
    D_0022138C = Lerp(0.010000000707805157f, 0.0050000003539025784f, (float)D_00221420 / 10.0f);
    Resolve(&setup->link0C);
    Resolve(&setup->link10);
    Resolve(&setup->link14);
    Resolve(&setup->link140);
    Resolve(&setup->panel);
    Resolve(&setup->link40);
    for (i = 0; i < 20; i++) {
        if (i < 1) {
            if (ResolveObject(&setup->covers[i]) && moved)
                setup->covers[i]->flags |= 0x10;
        }
        if (i < 2) {
            if (ResolveObject(&setup->lamps[i]) && moved)
                setup->lamps[i]->flags |= 0x10;
        }
        if (i < 2) {
            if (ResolveObject(&setup->doors[i]) && moved)
                setup->doors[i]->flags |= 0x10;
        }
        if (i < 2) {
            if (ResolveObject(&setup->guards[i]) && moved)
                setup->guards[i]->flags |= 0x10;
        }
        if (i < 4)
            ResolveObject(&setup->marks[i]);
        if (i < 4)
            ResolveObject(&setup->effects[i]);
        if (i < 20) {
            if (ResolveObject(&setup->crew[i])) {
                Object *member = setup->crew[i];

                if (lowered) {
                    if (member->model->hash == 0x96C105E2)
                        func_197308(member);
                    else if (i != 0)
                        member->flags |= 0x30;
                } else if (member->model->hash == 0xFD049856) {
                    member->flags |= 0x30;
                }
            }
        }
    }
    if (passed) {
        Object *member = setup->crew[3];
        Vec3 pos;

        func_18D070(member, &pos);
        Copy(&member->pos, &pos);
        member->mode = 2;
        member->flags &= ~0x20;
        member->flags |= 0x10;
    } else {
        Object *exit = setup->exit;

        exit->mode = 0;
        exit->flags |= 0x20;
    }
    if (solid) {
        InitNode(node, o);
        Register(node, CollisionFlags(node->owner));
    }
    setup->started = 0;
    if (moved) {
        ((Panel *)setup->panel)->flags &= ~1;
    } else {
        setup->lower->flags |= 0x20;
        setup->upper->flags |= 0x20;
    }
    setup->speed = D_0022138C;
    o->model->parts[o->part].speed = 6.0f;
    setup->timer = 0;
    D_00221394 = 0.0f;
    return 1;
}
