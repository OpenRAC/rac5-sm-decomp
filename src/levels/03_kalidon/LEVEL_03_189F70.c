/* RAC5 role
 * Symbol: func_189F70
 * Name: Lvl3Bomb::activate
 * Kind: inferred
 * Subsystem: Gameplay / Traps
 * Confidence: medium
 * Behavior: Activates a bomb that follows a path. It turns the stored path
 *   offset into a pointer and fails when there is none, places the bomb on its
 *   current path point, selects the next point (wrapping to the first), and
 *   sets the target one unit away in that direction. It converts the speed to
 *   a per-frame value, sets the draw distances, builds the collision flag word
 *   from the model entry and registers the bomb's proxy in the near or far
 *   collision list.
 * Evidence: The function is installed as the activate callback of the class
 *   named Lvl3Bomb. func_081B70 returns two box corners whose size is compared
 *   with 8, and func_0951A0 inserts the proxy in one of the lists at
 *   D_0024A578. The conversion factor is one thirtieth.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x189F70; one complete USA placement
 */

/* LEVEL_03.REL:0x189F70 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec3 pos;
    float w;
} PathPoint;

typedef struct {
    int w_00;
    PathPoint *points_04;
    char pad_08[0xC];
    unsigned short count_14;
} Path;

typedef struct {
    float speed_00;
    Vec3 target_04;
    Path *path_10;
    int w_14;
    unsigned char current_18;
    unsigned char next_19;
} Settings;

typedef struct {
    char pad_00[0xC];
    int a_0C;
    int b_10;
    int c_14;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs_04;
    char pad_08[0x37];
    unsigned char sel_3F;
} Cfg;

typedef struct Obj Obj;

typedef struct {
    int w_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char far_0F;
    Obj *owner_10;
    int link_14;
} Node;

typedef struct {
    char pad_00[0x68];
} Entry;

struct Obj {
    char pad_00[0x30];
    Vec3 pos_30;
    float w_3C;
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    Settings *settings_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xE];
    unsigned char b_76;
    unsigned char b_77;
};

extern char *D_0021F414;
extern Entry D_0024A578[];

extern float sqrtf(float x);
extern int func_081B70(Vec4 *a, Vec4 *b, void *c);
extern void func_0951A0(Entry *e, Node *s, Vec4 *a, Vec4 *b, unsigned int fl);

static __inline__ int ResolvePath(Path **link)
{
    if (*link == 0) {
        return 0;
    }
    *link = (Path *)(D_0021F414 + (int)*link);
    return 1;
}

static __inline__ void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float len;
    float inv;

    len = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(len < 2.384185791015625e-07f)) {
        inv = 1.0f / sqrtf(len);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ int IsFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddProxy(Obj *o, Node *node)
{
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    unsigned int base;
    int far;

    node->kind_0E = 2;
    node->owner_10 = o;
    node->link_14 = 0;
    node->w_00 = 0;
    rec = &o->cfg_40->recs_04[o->idx_44];
    base = o->flags_64 & 0x1420;
    fl = base | 1;
    if (rec->a_0C != 0) {
        fl = base | 0x81;
    }
    if (rec->b_10 != 0) {
        fl |= 0x100;
    }
    if (rec->c_14 != 0) {
        fl |= 0x200;
    }
    if (o->cfg_40->sel_3F == 1) {
        fl |= 0x800;
    }
    if ((o->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    if (func_081B70(&p0, &p1, o) != 0) {
        far = IsFar(&p0, &p1);
        node->far_0F = far;
        func_0951A0(&D_0024A578[far], node, &p0, &p1, fl);
    }
}

int func_189F70(Obj *o)
{
    Settings *settings;
    Node *node;

    settings = o->settings_54;
    node = o->node_58;
    if (!ResolvePath(&settings->path_10)) {
        return 0;
    }
    Copy3(&o->pos_30, &settings->path_10->points_04[settings->current_18].pos);
    settings->next_19 = settings->current_18 + 1;
    if (settings->current_18 >= settings->path_10->count_14) {
        settings->next_19 = 0;
    }
    Sub(&settings->target_04, &settings->path_10->points_04[settings->next_19].pos, &o->pos_30);
    Normalize(&settings->target_04);
    Add(&settings->target_04, &settings->target_04, &o->pos_30);
    settings->speed_00 *= 0.03333333507180214f;
    o->b_77 = 0x28;
    o->b_76 = 0x40;
    AddProxy(o, node);
    o->flags_64 |= 0x20000;
    return 1;
}
