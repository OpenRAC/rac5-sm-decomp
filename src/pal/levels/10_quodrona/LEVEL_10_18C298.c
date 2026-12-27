/* RAC5 role
 * Symbol: func_18C298
 * Name: Level10CrateDoor::update
 * Kind: descriptive
 * Subsystem: Moby classes / Level10CrateDoor
 * Confidence: high
 * Behavior: While the door is in state 1 it adds a constant to the turn
 *   speed, turns the up and forward rows of its matrix by that step and sums
 *   the angle. When the angle reaches a quarter turn it plays a sound, removes
 *   the overshoot from the last step, enters state 2 and throws a burst of 100
 *   particles along the door edge. It then rebuilds its display flags and
 *   links its collision box in the small or large pool, or unlinks it when no
 *   box is available. Returns nothing.
 * Evidence: The class table names this slot Level10CrateDoor::update. The
 *   limit is 1.5707964, func_127168 receives the sine and cosine of the step,
 *   and func_0823F0 with func_0958E0 fill and insert the box in one entry of
 *   D_00238AF8 depending on an extent of 8 units. The meaning of the effect
 *   parameters passed to func_102898 is only partly known.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x18D710
 */

/* LEVEL_10.REL:0x18D710 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Marker {
    char pad00[0x14];
    float a, b, c, d;
} Marker;

typedef struct Node Node;
struct Node {
    Node *next;
    char pad04[0xB];
    unsigned char big;
    void *owner;
    Node *prev;
    float angle;
    float speed;
};

typedef struct {
    char pad00[0xC];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Row;

typedef struct Tbl {
    char pad00[4];
    Row *rows;
    char pad08[0x37];
    unsigned char b3F;
} Tbl;

typedef struct Obj {
    Vec3 right;
    float w0C;
    Vec3 up;
    float w1C;
    Vec3 forward;
    float w2C;
    Vec3 pos;
    char pad3C[4];
    Tbl *tbl;
    unsigned char idx;
    unsigned char state;
    char pad46[0x12];
    Node *st;
    char pad5C[8];
    unsigned int flags;
} Obj;

typedef struct Fx {
    Vec3 up;
    float w0C;
    Vec3 right;
    float w1C;
    Vec3 forward;
    Vec3 pos;
    float spreadX;
    float spreadY;
    char *tbl;
} Fx;

typedef struct {
    char pad00[0x68];
} Pool;

extern float cosf(float x);
extern float sqrtf(float x);
extern void func_081000(Obj *o, Marker *m, int a, int b, int c, int d, int e, int f, float f0, float f1, float f2, float f3);
extern void func_127168(float s, float c, Vec3 *a, Vec3 *b, Vec3 *oa, Vec3 *ob);
extern void func_102898(int effect, Fx *fx, int count, float x, float y);
extern int func_0823F0(float *lo, float *hi, void *owner);
extern void func_0958E0(Pool *pool, Node *st, float *lo, float *hi, unsigned int fl);
extern Marker *D_00211478;
extern int D_00211474;
extern char D_003A0028[];
extern Pool D_00238AF8[];

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec3 *out, Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Negate(Vec3 *out, Vec3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ int Bounds(float *lo, float *hi, void *owner)
{
    return func_0823F0(lo, hi, owner);
}

static __inline__ void Unlink(Node *n)
{
    if (n->prev != 0) {
        n->prev->next = n->next;
        if (n->next != 0) {
            n->next->prev = n->prev;
        }
        n->prev = 0;
    }
}

static __inline__ int IsFar(float *a, float *b)
{
    float dx = b[0] - a[0];
    float dz = b[2] - a[2];

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Turn(Obj *o, float angle)
{
    float c;
    float s;

    c = cosf(angle);
    s = Sqrt(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }
    func_127168(s, c, &o->up, &o->forward, &o->up, &o->forward);
}

static __inline__ void Burst(Obj *o)
{
    Fx fx;

    fx.tbl = D_003A0028;
    Copy(&fx.right, &o->right);
    Negate(&fx.forward, &o->forward);
    Copy(&fx.up, &o->up);
    Add(&fx.pos, &o->pos, &o->up);
    fx.w1C = 1.0f;
    fx.w0C = 1.0f;
    fx.pos.y += 0.2f;
    fx.spreadX = 0.1745329350233078f;
    fx.spreadY = 0.3490658700466156f;
    func_102898(D_00211474, &fx, 100, 0.0f, 0.0f);
}

static __inline__ void Refresh(Obj *o, Node *st)
{
    float a[4];
    float b[4];
    float *lo;
    int big;
    int idx;
    unsigned int f;
    unsigned int fl;
    Row *row;

    f = o->flags & 0x1420;
    row = &o->tbl->rows[o->idx];
    fl = f | 1;
    if (row->w0C != 0) {
        fl = f | 0x81;
    }
    if (row->w10 != 0) {
        fl |= 0x100;
    }
    if (row->w14 != 0) {
        fl |= 0x200;
    }
    if (o->tbl->b3F == 1) {
        fl |= 0x800;
    }
    if ((o->flags >> 3) & 1) {
        fl |= 0x400;
    }
    if (Bounds(a, b, st->owner)) {
        big = IsFar(a, b);
        lo = a;
        idx = big;
        Unlink(st);
        st->big = big;
        func_0958E0(&D_00238AF8[idx], st, lo, b, fl);
    } else {
        Unlink(st);
    }
}

void func_18C298(Obj *o)
{
    Node *st;
    int turned;
    float over;

    if (o->state == 1) {
        st = o->st;
        turned = 0;
        st->speed = st->speed + (0.006981318f * STEP * STEP);
        st->angle = st->angle + st->speed;
        over = st->angle - 1.5707964f;
        if (0.0f <= over) {
            if (D_00211478 != 0) {
                func_081000(o, D_00211478, 0, 0, 0, 0, 0, 1, D_00211478->a, D_00211478->b, D_00211478->c, D_00211478->d);
            }
            turned = 1;
            o->state = 2;
            st->speed = st->speed - over;
        }
        Turn(o, st->speed);
        if (turned) {
            Burst(o);
        }
        Refresh(o, st);
    }
}
