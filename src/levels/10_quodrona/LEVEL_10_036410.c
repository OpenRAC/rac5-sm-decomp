/* RAC5 role
 * Symbol: func_036410
 * Name: UpdatePlayer
 * Kind: descriptive
 * Subsystem: Player / Update
 * Confidence: high
 * Behavior: Per-frame update of the player. It counts a cooldown down, makes
 *   the player the current one and copies a default vector, then hands the
 *   frame to an installed handler if there is one. Otherwise it runs the
 *   input, movement and collision steps, twice while bit 47 of the player
 *   flags is set, copies the hidden bit of the body to the carried and
 *   attached objects, clears the per-frame state and files the player in the
 *   collision grid.
 * Evidence: func_013400 receives 0.0167, one frame time, and func_013410 is
 *   called after the steps. func_0958E0 is the grid insertion and func_0823F0
 *   returns the bounding box; the grid is chosen by a size above 8.
 *   func_024830 tests category 21 for the gadget in hand before func_153A20 is
 *   called with 12.0. What the byte D_001FD630 means to the two passes is
 *   inferred from its value: it is set in the first pass and after the last.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x036410; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x036410 */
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
    char pad18[0x1C];
} Part;

typedef struct Model {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Object {
    char pad00[0x40];
    Model *model;
    unsigned char part;
    char pad45[0x1F];
    unsigned int flags;
} Object;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char grid;
    Object *owner;
    struct Proxy **link;
} Proxy;

typedef struct Player Player;

struct Player {
    char pad000[0x30];
    Vec4 pos;
    char pad040[0x98];
    int w0D8;
    char pad0DC[0x14];
    int cooldown;
    char pad0F4[4];
    int gadget;
    char pad0FC[0x4A0];
    Object *body;
    Object *p5A0;
    Object *p5A4;
    Object *p5A8;
    Object *p5AC;
    char pad5B0[4];
    int w5B4;
    Object *parts[6];
    char pad5D0[0x390];
    unsigned long flags;
    char pad968[0x7C];
    float f9E4;
    char pad9E8[0xBC];
    Vec3 velocity;
    char padAB0[0x8C];
    Vec3 fB3C;
    char padB48[0x28C];
    void (**handler)(Player *);
    char padDD8[0x1DC];
    Vec3 lastVelocity;
    char padFC0[0xC];
    unsigned char bFCC;
    char padFCD[3];
    Proxy proxy;
};

typedef struct Grid {
    char pad00[0x68];
} Grid;

extern Vec3 D_00216DE0;
extern Vec3 D_00241FB8;
extern struct {
    Player *current;
} D_001FD5E4;
extern unsigned char D_001FD630;
extern float D_0023E408[];
extern Grid D_00238AF8[];

extern void func_062268(Player *p);
extern void func_04BD58(Player *p, float dt);
extern void func_013400(float dt);
extern void func_049BE8(Player *p);
extern void func_03C700(Player *p);
extern void func_03FB20(Player *p);
extern void func_040780(Player *p);
extern void func_03D5E0(void);
extern void func_03D228(Player *p, float dt);
extern void func_022950(Player *p, float dt);
extern int func_04A810(Player *p);
extern void func_04A7E8(Player *p);
extern void func_05AC70(Player *p);
extern int func_024830(int category, int selector);
extern void func_153A20(float v);
extern void func_013410(void);
extern void func_02A6C0(float *a, float *b, float *c);
extern int func_0823F0(Vec4 *low, Vec4 *high, Object *o);
extern void func_0958E0(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);

static inline void Copy(Vec3 *to, const Vec3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static inline int IsHidden(Object *o)
{
    return ((int)o->flags >> 22) & 1;
}

static inline void SetHidden(Object *o, int hidden)
{
    if (o != 0)
        o->flags = (o->flags & ~0x400000) | (hidden << 22);
}

static inline void Unlink(Proxy *p)
{
    if (p->link != 0) {
        *p->link = p->next;
        if (p->next != 0)
            p->next->link = p->link;
        p->link = 0;
    }
}

static inline int IsLarge(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void Link(Proxy *p, Vec4 *low, Vec4 *high, int grid, unsigned int flags)
{
    Unlink(p);
    p->grid = grid;
    func_0958E0(&D_00238AF8[grid], p, low, high, flags);
}

static inline unsigned int ProxyFlags(Object *o)
{
    unsigned int base;
    unsigned int plain;
    unsigned int bits;
    Part *part;

    part = &o->model->parts[o->part];
    base = o->flags & 0x1420;
    plain = base | 1;
    bits = base | 0x81;
    if (part->w0C == 0)
        bits = plain;
    if (part->w10 != 0)
        bits |= 0x100;
    if (part->w14 != 0)
        bits |= 0x200;
    if (o->model->kind == 1)
        bits |= 0x800;
    if ((o->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static inline void UpdateProxy(Proxy *p)
{
    Vec4 low;
    Vec4 high;
    unsigned int flags;

    flags = ProxyFlags(p->owner) | 0x40;
    if (func_0823F0(&low, &high, p->owner))
        Link(p, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(p);
}

void func_036410(Player *p, float dt)
{
    Vec3 up;
    unsigned int i;
    int step;
    int hidden;

    if (p->cooldown != 0)
        p->cooldown--;
    up = D_00216DE0;
    D_001FD5E4.current = p;
    D_00241FB8 = up;
    if (p->handler != 0) {
        (*p->handler)(p);
        return;
    }
    if (p->body == 0) {
        if (p->w5B4 == 0)
            return;
        func_062268(p);
    }
    func_04BD58(p, dt);
    func_013400(0.0167f);
    Copy(&p->lastVelocity, &p->velocity);
    if (p->flags & 0x800000000000) {
        for (step = 0; step < 2; step++) {
            D_001FD630 = step == 0;
            func_049BE8(p);
            func_03C700(p);
            func_03FB20(p);
            func_040780(p);
            ((void (*)(Player *p))func_03D5E0)(p);
            func_03D228(p, dt);
            func_022950(p, dt);
        }
        D_001FD630 = 1;
        if (func_04A810(p)) {
            func_04A7E8(p);
            func_05AC70(p);
        }
    } else {
        func_049BE8(p);
    }
    hidden = IsHidden(p->body);
    SetHidden(p->p5A4, hidden);
    SetHidden(p->p5A8, hidden);
    SetHidden(p->p5A0, hidden);
    SetHidden(p->p5AC, hidden);
    for (i = 0; i < 6; i++)
        SetHidden(p->parts[i], hidden);
    if (func_024830(21, p->gadget))
        func_153A20(12.0f);
    func_013410();
    func_02A6C0(&p->fB3C.x, &p->pos.x, D_0023E408);
    p->w0D8 = 0;
    p->flags &= ~0x80000000000000;
    p->f9E4 = 1.0f;
    p->bFCC = 0;
    UpdateProxy(&p->proxy);
}
