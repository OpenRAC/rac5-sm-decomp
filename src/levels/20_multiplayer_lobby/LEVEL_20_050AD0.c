/* RAC5 role
 * Symbol: func_050AD0
 * Name: PushTouchedObjects
 * Kind: descriptive
 * Subsystem: Player / Contact pushes
 * Confidence: medium
 * Behavior: Takes a point 0.6 units ahead of the object along the direction
 *   of its linked actor and collects up to eight objects whose body touches a
 *   sphere of radius 0.5 around it. Only objects of categories 1 and 5 that
 *   have a hit callback and a body entry count, and the linked actor itself is
 *   skipped. Each collected object then receives event 2 with a unit
 *   horizontal direction away from the actor. A status flag is set when at
 *   least one object is found.
 * Evidence: func_073EC0 gathers list entries inside a box for the two
 *   regions at D_00135D78 and func_01AEF8 tests a sphere against the body
 *   shapes of an object. The callback at offset 0x20 of the class record takes
 *   a strength, an event number, a point, a direction and a source. The
 *   meaning of event 2 and of the flag in D_00143158 is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x050AD0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x050AD0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;
struct Cfg {
    unsigned char kind;
    char pad[3];
    int data;
};
struct Row {
    char pad[0x10];
    struct Cfg *cfg;
    char pad2[0x34 - 0x14];
};
struct Obj;
struct Cls {
    char pad0[4];
    struct Row *rows;
    char pad1[0x20 - 8];
    int (*fn)(float, struct Obj *, int, int, Vec4 *, Vec3 *, struct Obj *);
    char pad2[0x3F - 0x24];
    unsigned char type;
};
struct Obj {
    char pad0[0x20];
    Vec3 dir;
    char pad1[4];
    Vec4 pos;
    struct Cls *cls;
    unsigned char idx;
    char pad2[0x59C - 0x45];
    struct Obj *tgt;
};
struct Ent {
    int pad;
    struct Obj *obj;
};
typedef struct Box {
    Vec4 lo;
    Vec4 hi;
} Box;
struct Slot {
    char pad[0x68];
};
struct Tab {
    char pad[0x44];
    unsigned char flags;
};
extern struct Slot D_00135D78[2];
extern struct Ent **D_00135E48;
extern struct Tab D_00143158;
extern int func_073EC0(struct Ent **list, struct Slot *s, Vec4 *lo, Vec4 *hi, int a, int b);
extern int func_01AEF8(float radius, Vec4 *pos, int shapes, int count, struct Obj *o);
extern float sqrtf(float x);

static inline void Copy(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void AddScaled(Vec4 *out, Vec4 *a, Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void SetLength2D(Vec3 *v, float length)
{
    float len = v->x * v->x + v->z * v->z;

    if (!(len < 2.3841858e-7f)) {
        len = length / sqrtf(len);
        v->x = len * v->x;
        v->z = len * v->z;
    }
}

static inline struct Ent **Gather(Vec4 *lo, Vec4 *hi, int a, int b)
{
    struct Ent **cur = D_00135E48;
    struct Slot *s = D_00135D78;

    do {
        cur += func_073EC0(cur, s, lo, hi, a, b);
        s++;
    } while (s < D_00135D78 + 2);
    return cur;
}

static inline struct Ent **GatherAround(Vec4 *center, float radius, int a, int b)
{
    Box box;

    box.lo.x = center->x - radius;
    box.lo.y = center->y - radius;
    box.lo.z = center->z - radius;
    box.hi.x = center->x + radius;
    box.hi.y = center->y + radius;
    box.hi.z = center->z + radius;
    return Gather(&box.lo, &box.hi, a, b);
}

void func_050AD0(struct Obj *o)
{
    Vec4 center;
    struct Ent **cur;
    struct Ent **p;
    struct Ent **end;
    int count;
    int n;
    int i;

    Copy(&center, &o->pos);
    AddScaled(&center, &center, &o->tgt->dir, 0.6f);
    cur = GatherAround(&center, 0.5f, 0x69, 1);
    {
        struct Obj *hits[8];

        count = cur - D_00135E48;
        p = D_00135E48;
        end = p + count;
        n = 0;
        for (; p != end; p++) {
            struct Obj *obj = (*p)->obj;
            struct Cls *c = obj->cls;
            struct Cfg *cfg;

            if (c->rows == 0 || c->fn == 0)
                continue;
            if (c->type != 1 && c->type != 5)
                continue;
            cfg = c->rows[obj->idx].cfg;
            if (cfg == 0)
                continue;
            if (obj == o->tgt)
                continue;
            if ((unsigned char)func_01AEF8(0.5f, &center, cfg->data, cfg->kind, obj)) {
                hits[n++] = obj;
                D_00143158.flags |= 1;
                if (n >= 8)
                    break;
            }
        }
        for (i = 0; i < n; i++) {
            struct Obj *obj = hits[i];
            Vec3 dir;

            dir.x = obj->pos.x - o->tgt->pos.x;
            dir.z = obj->pos.z - o->tgt->pos.z;
            SetLength2D(&dir, 1.0f);
            obj->cls->fn(1.0f, obj, 2, 1, &center, &dir, o->tgt);
        }
    }
}
