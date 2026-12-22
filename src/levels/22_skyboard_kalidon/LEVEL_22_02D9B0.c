/* RAC5 role
 * Symbol: func_02D9B0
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
 * Evidence: func_012DA0 receives 0.0167, one frame time, and func_012DB0 is
 *   called after the steps. func_086340 is the grid insertion and func_0742F0
 *   returns the bounding box; the grid is chosen by a size above 8.
 *   func_01FD00 tests category 21 for the gadget in hand before func_10D2E0 is
 *   called with 12.0. What the byte D_001539B0 means to the two passes is
 *   inferred from its value: it is set in the first pass and after the last.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x02D9B0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x02D9B0 */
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

extern Vec3 D_0016B2E0;
extern Vec3 D_0018A7B8;
extern struct {
    Player *current;
} D_00153964;
extern unsigned char D_001539B0;
extern float D_00186C08[];
extern Grid D_001812F8[];

extern void func_0590A8(Player *p);
extern void func_042F50(Player *p, float dt);
extern void func_012DA0(float dt);
extern void func_040F88(Player *p);
extern void func_033AA0(Player *p);
extern void func_036EC0(Player *p);
extern void func_037B20(Player *p);
extern void func_034980(void);
extern void func_0345C8(Player *p, float dt);
extern void func_01E090(Player *p, float dt);
extern int func_041A48(Player *p);
extern void func_041A20(Player *p);
extern void func_051730(Player *p);
extern int func_01FD00(int category, int selector);
extern void func_10D2E0(void);
extern void func_012DB0(void);
extern void func_024E80(float *a, float *b, float *c);
extern int func_0742F0(Vec4 *low, Vec4 *high, Object *o);
extern void func_086340(Grid *grid, Proxy *proxy, Vec4 *low, Vec4 *high, unsigned int flags);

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
    func_086340(&D_001812F8[grid], p, low, high, flags);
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
    if (func_0742F0(&low, &high, p->owner))
        Link(p, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(p);
}

void func_02D9B0(Player *p, float dt)
{
    Vec3 up;
    unsigned int i;
    int step;
    int hidden;

    if (p->cooldown != 0)
        p->cooldown--;
    up = D_0016B2E0;
    D_00153964.current = p;
    D_0018A7B8 = up;
    if (p->handler != 0) {
        (*p->handler)(p);
        return;
    }
    if (p->body == 0) {
        if (p->w5B4 == 0)
            return;
        func_0590A8(p);
    }
    func_042F50(p, dt);
    func_012DA0(0.0167f);
    Copy(&p->lastVelocity, &p->velocity);
    if (p->flags & 0x800000000000) {
        for (step = 0; step < 2; step++) {
            D_001539B0 = step == 0;
            func_040F88(p);
            func_033AA0(p);
            func_036EC0(p);
            func_037B20(p);
            ((void (*)(Player *p))func_034980)(p);
            func_0345C8(p, dt);
            func_01E090(p, dt);
        }
        D_001539B0 = 1;
        if (func_041A48(p)) {
            func_041A20(p);
            func_051730(p);
        }
    } else {
        func_040F88(p);
    }
    hidden = IsHidden(p->body);
    SetHidden(p->p5A4, hidden);
    SetHidden(p->p5A8, hidden);
    SetHidden(p->p5A0, hidden);
    SetHidden(p->p5AC, hidden);
    for (i = 0; i < 6; i++)
        SetHidden(p->parts[i], hidden);
    if (func_01FD00(21, p->gadget))
        ((void (*)(float v))func_10D2E0)(12.0f);
    func_012DB0();
    func_024E80(&p->fB3C.x, &p->pos.x, D_00186C08);
    p->w0D8 = 0;
    p->flags &= ~0x80000000000000;
    p->f9E4 = 1.0f;
    p->bFCC = 0;
    UpdateProxy(&p->proxy);
}
