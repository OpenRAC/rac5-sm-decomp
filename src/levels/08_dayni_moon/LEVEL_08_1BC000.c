/* RAC5 role
 * Symbol: func_1BC000
 * Name: MicrobotTossBomb_Update
 * Kind: descriptive
 * Subsystem: Weapons / Microbot bomb
 * Confidence: high
 * Behavior: In mode 2 it rebuilds the collision bits, computes the bounds
 *   and moves the proxy into the pool for small or large boxes, or unlinks it
 *   when there are no bounds. It then lowers the life by one and the blink
 *   counter by one: at the end of the life func_1BC540 is called, and when the
 *   blink counter runs out the light toggles between two colours and the
 *   counter restarts with 3 to 30 frames in proportion to the remaining life
 *   of 300. Mode 3 is handed to func_1BC5F8.
 * Evidence: The function is the update slot of the class MicrobotTossBomb.
 *   func_089D30 returns the two box corners, func_09D490 is the proxy
 *   registration, and func_1BC5F8 moves the object along its velocity. That
 *   func_1BC540 is the explosion is likely from its use at the end of the
 *   life, but it was not checked here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1BC000; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1BC000 */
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

typedef struct Obj Obj;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[8];
    unsigned short flags;
    unsigned char type;
    unsigned char pool;
    Obj *owner;
    struct Proxy *prev;
} Proxy;

typedef struct State {
    int pad00;
    Proxy proxy;
    char pad1C[0x20];
    int blinkTime;
} State;

struct Obj {
    char pad00[0x40];
    Model *model;
    unsigned char part;
    unsigned char mode;
    unsigned char lit;
    char pad47[0x11];
    State *state;
    char pad5C[8];
    unsigned int flags;
    unsigned int color68;
    unsigned int color;
    float life;
};

typedef struct Pool {
    char pad00[0x68];
} Pool;

extern Pool D_0027E978[];

extern int func_089D30(Vec4 *lo, Vec4 *hi, Obj *o);
extern void func_09D490(Pool *pool, Proxy *proxy, Vec4 *lo, Vec4 *hi, unsigned int bits);
extern void func_1BC540(Obj *o);
extern void func_1BC5F8(Obj *o);

static __inline__ void Unlink(Proxy *p)
{
    if (p->prev != 0) {
        p->prev->next = p->next;
        if (p->next != 0)
            p->next->prev = p->prev;
        p->prev = 0;
    }
}

static __inline__ int IsBig(Vec4 *lo, Vec4 *hi)
{
    float dx = hi->x - lo->x;
    float dz = hi->z - lo->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Move(Proxy *p, Vec4 *lo, Vec4 *hi, unsigned int bits, int pool)
{
    Unlink(p);
    p->pool = pool;
    func_09D490(&D_0027E978[pool], p, lo, hi, bits);
}

static __inline__ unsigned int GetBits(Obj *o)
{
    unsigned int bits;
    unsigned int keep;
    unsigned int plain;
    Part *part;

    part = &o->model->parts[o->part];
    keep = o->flags & 0x1420;
    plain = keep | 1;
    bits = keep | 0x81;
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

static __inline__ void Update(Obj *o, Proxy *p)
{
    Vec4 lo;
    Vec4 hi;
    unsigned int bits;

    bits = GetBits(o) | 0x1000;
    if (func_089D30(&lo, &hi, p->owner) != 0)
        Move(p, &lo, &hi, bits, IsBig(&lo, &hi));
    else
        Unlink(p);
}

void func_1BC000(Obj *o)
{
    State *st;
    float left;

    st = o->state;
    switch (o->mode) {
    case 0:
    case 1:
        break;
    case 2:
        Update(o, &st->proxy);
        o->life = o->life - 1.0f;
        st->blinkTime--;
        if (o->life <= 0.0f) {
            func_1BC540(o);
        } else if (st->blinkTime <= 0) {
            o->lit = !o->lit;
            left = o->life / 300.0f;
            o->state->blinkTime = left * 27.0f + 3.0f;
            if (o->lit)
                o->color = 0xFF00C8FF;
            else
                o->color = 0xFF000000;
        }
        break;
    case 3:
        func_1BC5F8(o);
        break;
    }
}
