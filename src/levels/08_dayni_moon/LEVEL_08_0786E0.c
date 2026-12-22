/* RAC5 role
 * Symbol: func_0786E0
 * Name: UpdateChainNode
 * Kind: inferred
 * Subsystem: Metalis / Chained effect
 * Confidence: medium
 * Behavior: Updates one node of a drifting chain effect. It copies the
 *   node's position from its source and on to its linked node, advances an
 *   angle byte by a configured step and moves the position slightly away from
 *   the aim point. Two timers alternate: while the blend runs it counts to one
 *   and then picks a new offset and a random pause, and after the pause it
 *   picks a random blend speed. All chained nodes copy their source positions,
 *   and for every node but the first the aim point follows a base point plus
 *   the blended offset.
 * Evidence: RandomRange is called with tlo and thi for the pause and with
 *   rlo and rhi for the blend time, func_078F28 writes the new offset into the
 *   field a after b received the old one, func_079070 is called for each
 *   chained node when the offset changed, and own->first is compared with the
 *   node. What the chain depicts is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0786E0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0786E0 */
typedef struct V3 {
    float x, y, z;
} V3;
struct Child;
typedef struct CSub {
    unsigned char pad00[8];
    V3 *src;
    struct Child *next;
    unsigned char pad10[0x14 - 0x10];
} CSub;
typedef struct Child {
    unsigned char pad00[0x0C];
    V3 pos;
    unsigned char pad18[0x30 - 0x18];
    CSub sub;
} Child;
typedef struct Link {
    unsigned char pad00[6];
    unsigned char b6;
    unsigned char pad07[0x0C - 7];
    V3 pos;
    unsigned char pad18[0x20 - 0x18];
    V3 tgt;
} Link;
typedef struct Sub {
    V3 *src;
    Link *link;
    float f38;
    float *vel;
    Child *child;
    unsigned char pad14[0x1C - 0x14];
    V3 *base;
    float rate;
    V3 a;
    float t;
    V3 b;
} Sub;
typedef struct Part {
    unsigned char pad00[6];
    unsigned char b6;
    unsigned char pad07[0x0C - 7];
    V3 pos;
    unsigned char pad18[0x20 - 0x18];
    V3 tgt;
    unsigned char pad2C[0x30 - 0x2C];
    Sub sub;
} Part;
typedef struct Owner {
    unsigned char pad00[0x1C];
    V3 *spawn;
    unsigned char pad20[0x40 - 0x20];
    Part *first;
    unsigned char pad44[0x4A - 0x44];
    unsigned char id;
} Owner;
typedef struct Cfg {
    unsigned char pad00[0x1C];
    int id;
    unsigned char pad20[0x24 - 0x20];
    float tlo, thi;
    unsigned char pad2C[0x38 - 0x2C];
    unsigned int count;
    unsigned char pad3C[0x50 - 0x3C];
    float rlo, rhi;
    unsigned char pad58[0x5C - 0x58];
    unsigned char add;
} Cfg;

extern int rand(void);
extern float fabsf(float x);
extern void func_078F28(V3 *, Owner *, Cfg *);
extern void func_079070(V3 *, void *, Owner *, Cfg *);

static __inline__ void Copy(V3 *out, V3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Subtract(V3 *out, V3 *a, V3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(V3 *out, V3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void AddScaled(V3 *out, V3 *a, V3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void SetXYZ(V3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ int IsZero(float value)
{
    int zero = fabsf(value) <= 0.00001f;

    return (unsigned char)zero;
}

static __inline__ float RandomRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * 4.656612873077393e-10f);
}

void func_0786E0(Owner *own, Cfg *cfg, Part *p)
{
    V3 d;
    V3 offset;
    Sub *sub;
    Child *child;
    CSub *next;
    int moved;
    unsigned int n;

    if (p == 0) {
        return;
    }
    sub = &p->sub;
    Copy(&p->pos, sub->src);
    Copy(&sub->link->pos, &p->pos);
    sub->link->b6 = p->b6 += cfg->add;
    if (own->id == cfg->id && p == own->first) {
        Copy(&p->tgt, own->spawn);
    }
    moved = 0;
    if (!IsZero(sub->rate)) {
        sub->t += sub->rate;
        if (sub->t > 1.0f) {
            Copy(&sub->b, &sub->a);
            moved = 1;
            if (p != own->first) {
                func_078F28(&sub->a, own, cfg);
            }
            sub->t = RandomRange(cfg->tlo, cfg->thi);
            sub->rate = 0.0f;
        }
    } else {
        sub->t -= 0.033333335f;
        if (sub->t <= 0.0f) {
            sub->rate = 0.033333335f / RandomRange(cfg->rlo, cfg->rhi);
        }
    }
    Subtract(&d, &p->tgt, &p->pos);
    AddScaled(&p->pos, &p->pos, &d, -0.03f);
    child = sub->child;
    for (n = 0; n < cfg->count && child != 0; n++) {
        next = &child->sub;
        Copy(&child->pos, next->src);
        if (moved) {
            func_079070(&child->pos, (char *)child + 0x44, own, cfg);
        }
        child = next->next;
    }
    if (p != own->first) {
        SetXYZ(&offset, (sub->a.x - sub->b.x) * sub->t + sub->b.x, (sub->a.y - sub->b.y) * sub->t + sub->b.y,
               (sub->a.z - sub->b.z) * sub->t + sub->b.z);
        AddScaled(&p->tgt, sub->base, (V3 *)sub->vel, sub->f38);
        Add(&p->tgt, &offset);
    }
    Copy(&sub->link->tgt, &p->tgt);
}
