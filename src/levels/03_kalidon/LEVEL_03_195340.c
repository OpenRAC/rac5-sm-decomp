/* RAC5 role
 * Symbol: func_195340
 * Name: Lvl3RedRobot::update
 * Kind: descriptive
 * Subsystem: Moby / Lvl3RedRobot
 * Confidence: high
 * Behavior: Update callback of the red robot. A robot of kind 1 that is
 *   still held only refreshes a flag bit from the mask of its holder and
 *   returns. Any other robot breaks apart: an effect starts one unit above its
 *   position, it leaves its linked list, a robot of kind 0 marks its slot in
 *   the table of its owner, and five parts are spawned at offsets rotated by
 *   the robot matrix. A robot with another kind than 0 is then torn down.
 * Evidence: The class callback table registers this function as the update
 *   of Lvl3RedRobot. func_0EE1C8 starts an effect at a position, func_1BFB10
 *   spawns an object from a hash, func_07C468 is the accepted tear-down
 *   helper, and func_018060 returns the global mask that is tested with the
 *   holder bit. The meaning of the flag bit 0x20 is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x195340; one complete USA placement
 */

/* LEVEL_03.REL:0x195340 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Mat {
    Vec4 r[4];
} Mat;

typedef struct Mat3 {
    Vec4 r[3];
} Mat3;

typedef struct Node Node;

struct Node {
    Node *next;
    char pad_04[0x10];
    Node *prev;
};

typedef struct Obj Obj;

typedef struct SlotTab {
    char pad_00[0x20];
    Obj *slots[0x1A];
    unsigned char done[8];
} SlotTab;

typedef struct Owner {
    char pad_00[0x54];
    SlotTab *tab;
} Owner;

typedef struct Holder {
    Owner *owner;
    char pad_04;
    signed char bit;
} Holder;

typedef struct Cfg {
    char pad_00[0x3F];
    unsigned char kind;
} Cfg;

struct Obj {
    Mat m;
    Cfg *cfg;
    char pad_44;
    unsigned char kind;
    unsigned char slot;
    char pad_47[0xD];
    Holder *holder;
    Node *node;
    char pad_5C[8];
    int flags;
};

extern float D_003B1E80[5];
extern int D_0023E128[5];
extern char D_0023E140[];
extern char D_0023E158[];
extern Vec3 D_00221458[5];

extern int func_018060(void);
extern void func_0EE1C8(int a, Vec4 *v);
extern void func_121E88(Mat3 *m, Obj *o);
extern void func_123DF0(Vec4 *out, Mat3 *m, Vec3 *v);
extern Obj *func_1BFB10(char *a, char *b, int c, Obj *o, Vec4 *v);
extern void func_07C468(Obj *o, int a);
extern void func_019338(Obj *o);

static __inline__ void CopyMat(Mat *d, Mat *s)
{
    float x2 = s->r[2].x, y2 = s->r[2].y, z2 = s->r[2].z, w2 = s->r[2].w;
    float x0 = s->r[0].x, y0 = s->r[0].y, z0 = s->r[0].z, w0 = s->r[0].w;
    float x1 = s->r[1].x, y1 = s->r[1].y, z1 = s->r[1].z, w1 = s->r[1].w;
    float x3 = s->r[3].x, y3 = s->r[3].y, z3 = s->r[3].z, w3 = s->r[3].w;

    d->r[2].x = x2;
    d->r[2].y = y2;
    d->r[2].z = z2;
    d->r[2].w = w2;
    d->r[0].x = x0;
    d->r[0].y = y0;
    d->r[0].z = z0;
    d->r[0].w = w0;
    d->r[1].x = x1;
    d->r[1].y = y1;
    d->r[1].z = z1;
    d->r[1].w = w1;
    d->r[3].x = x3;
    d->r[3].y = y3;
    d->r[3].z = z3;
    d->r[3].w = w3;
}

static __inline__ void AddScaled(Vec4 *o, Vec4 *v, float k)
{
    float x = v->x * k;
    float y = v->y * k;
    float z = v->z * k;
    float ox = o->x;
    float oy = o->y;
    float oz = o->z;

    o->x = ox + x;
    o->y = oy + y;
    o->z = oz + z;
}

static __inline__ void Unlink(Node *n)
{
    if (n->prev) {
        n->prev->next = n->next;
        if (n->next)
            n->next->prev = n->prev;
        n->prev = 0;
    }
}

static __inline__ void CopyPos(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void func_195340(Obj *o)
{
    Vec4 pos;
    Mat m;
    Mat3 mat;
    Vec4 out;
    int kind = o->kind;
    Holder *h = o->holder;
    Node *n = o->node;
    unsigned int i;

    if (kind == 1 && !(o->flags & 0x200000)) {
        int hide = 0;

        if (h->bit != -1) {
            int mask = func_018060();
            int bit = 1 << h->bit;

            if (!(mask & bit))
                hide = 1;
        }
        o->flags = (o->flags & ~0x20) | ((hide & 1) << 5);
        return;
    }
    CopyPos(&pos, &o->m.r[3]);
    pos.y += 1.0f;
    func_0EE1C8(0, &pos);
    Unlink(n);
    if (o->kind == 0) {
        SlotTab *t = h->owner->tab;
        int slot = o->slot;
        Obj **p;

        t->done[slot] = 1;
        p = t->slots;
        p += slot;
        (*p)->flags |= 0x20;
        (*p)->flags |= 0x10;
    }
    func_121E88(&mat, o);
    CopyMat(&m, &o->m);
    for (i = 0; i < 5; i++) {
        func_123DF0(&out, &mat, &D_00221458[i]);
        AddScaled(&m.r[3], &out, D_003B1E80[i]);
        func_1BFB10(D_0023E158, D_0023E140, D_0023E128[i], o, &out);
    }
    o->flags |= 0x10;
    if (o->kind != 0) {
        o->cfg->kind = 1;
        func_07C468(o, 1);
        o->cfg->kind = 5;
        func_019338(o);
    }
}
