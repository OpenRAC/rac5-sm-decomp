/* RAC5 role
 * Symbol: func_1C75F0
 * Name: TrainingDummy_Update
 * Kind: descriptive
 * Subsystem: Quodrona / Training dummy
 * Confidence: high
 * Behavior: Per-frame update of a training dummy. It takes its hidden flag
 *   and its transparency from a linked object and stops while hidden. Then it
 *   runs the current mode: a countdown to the next animation, a wait for the
 *   end of a reaction, a hit animation that marks two time windows, a slide
 *   along its path driven by a damped spring that also moves its collision
 *   proxy to the right grid, and a turn around at the end of the path. The
 *   sliding and turning modes also update the scaled matrix of the dummy and
 *   its inverse.
 * Evidence: config/levels/class_callbacks.tsv names it
 *   TrainingDummy::update. func_1C7EC0 is the accepted mode change,
 *   func_0955E0 and func_095BC8 insert and remove a collision proxy,
 *   func_1224C0 inverts a matrix. The object that gives the flag and the
 *   transparency is not identified.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1C75F0; one complete USA placement
 */

/* LEVEL_10.REL:0x1C75F0 */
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

typedef struct Vec2 {
    float x;
    float z;
} Vec2;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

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

typedef struct Dummy Dummy;

typedef struct Rail {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x2A];
    float alpha;
} Rail;

typedef struct Setup {
    char pad00[0x10];
    Rail *rail;
} Setup;

typedef struct Member {
    int w00;
    Matrix matrix;
    Matrix inverse;
} Member;

typedef struct Proxy {
    unsigned short handle;
    unsigned char kind;
    unsigned char grid;
    Dummy *owner;
    Vec3 low;
    Vec3 high;
    unsigned char next_grid;
    char pad21;
    unsigned short flags;
} Proxy;

typedef struct State {
    Proxy proxy;
    Member member;
    char padA8[8];
    Vec2 turn_speed;
    Vec2 direction;
    float length;
    float offset;
    float speed;
    int previous;
} State;

typedef union Flags {
    int word;
    struct {
        unsigned int low : 5;
        unsigned int hidden : 1;
        unsigned int rest : 26;
    } bits;
} Flags;

struct Dummy {
    Matrix matrix;
    Model *model;
    unsigned char part;
    unsigned char mode;
    unsigned char window;
    char pad47[0xD];
    Setup *setup;
    State *state;
    char pad5C[8];
    Flags flags;
    unsigned int color;
    char pad6C[4];
    float timer;
};

typedef struct Grid {
    char pad00[0x68];
} Grid;

extern "C" {
extern Vec3 D_002329E8;
extern const float D_002329F8[];
extern Vec3 D_00232A08;
extern float D_001F829C;
extern Grid D_00238AF8[];

extern unsigned int func_1F42D0(float value);
extern void func_1C7EC0(Dummy *o, unsigned int mode);
extern int func_07D0E8(Dummy *o, int a1);
extern float func_07D0C0(Dummy *o);
extern void func_095BC8(Grid *grid, unsigned int handle);
extern void func_0955E0(Grid *grid, Proxy *proxy, Vec3 *low, Vec3 *high, unsigned int flags);
extern int func_1224C0(Matrix *out, Matrix *in);
extern void func_013CB8(Dummy *o, Vec2 *work, Vec2 *direction, const float *settings);
}

static inline void Copy4(Vec4 *to, Vec4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    to->w = from->w;
}

static inline void Scale(Vec4 *out, Vec4 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static inline void Place(Member *member, Dummy *o, Vec3 *size)
{
    Scale(&member->matrix.right, &o->matrix.right, size->x);
    Scale(&member->matrix.up, &o->matrix.up, size->y);
    Scale(&member->matrix.forward, &o->matrix.forward, size->z);
    Copy4(&member->matrix.pos, &o->matrix.pos);
    func_1224C0(&member->inverse, &member->matrix);
}

static inline void Add(Vec3 *d, Vec3 *a, Vec4 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline unsigned int ProxyFlags(Dummy *o)
{
    unsigned int bits;
    unsigned int keep;
    unsigned int plain;
    Part *part;

    part = &o->model->parts[o->part];
    keep = o->flags.word & 0x1420;
    plain = keep | 1;
    if (part->w0C != 0)
        bits = keep | 0x81;
    else
        bits = plain;
    if (part->w10 != 0)
        bits |= 0x100;
    if (part->w14 != 0)
        bits |= 0x200;
    if (o->model->kind == 1)
        bits |= 0x800;
    if (((unsigned int)o->flags.word >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static inline void Unlink(Grid *grid, Proxy *proxy)
{
    if (proxy->handle != 0xFFFF) {
        func_095BC8(grid, proxy->handle);
        proxy->handle = 0xFFFF;
    }
}

static inline void Link(Proxy *proxy, int grid, Vec3 *low, Vec3 *high, unsigned int flags)
{
    Unlink(&D_00238AF8[proxy->grid], proxy);
    proxy->grid = grid;
    func_0955E0(&D_00238AF8[grid], proxy, low, high, flags);
}

static inline void Register(Proxy *proxy)
{
    Dummy *owner = proxy->owner;
    Vec3 low;
    Vec3 high;
    unsigned int flags;

    Add(&low, &proxy->low, &owner->matrix.pos);
    Add(&high, &proxy->high, &owner->matrix.pos);
    flags = ProxyFlags(owner) | proxy->flags;
    Link(proxy, proxy->next_grid, &low, &high, flags);
}

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *offset, float *speed, float target, float stiffness, float damping, float limit, int steps)
{
    int i;

    for (i = 0; i < steps; i++) {
        *speed = (target - *offset) * stiffness - *speed * damping;
        if (*speed > limit)
            *speed = limit;
        else if (*speed < -limit)
            *speed = -limit;
        *offset += *speed;
    }
}

static inline void Move(Vec4 *position, const Vec2 *direction, float distance)
{
    position->x += direction->x * distance;
    position->z += direction->z * distance;
}

static inline float Dot(const Vec4 *a, const Vec2 *b)
{
    return a->x * b->x + a->z * b->z;
}

static inline unsigned int MakeColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    return (a << 24) | (b << 16) | (g << 8) | r;
}

extern "C" void func_1C75F0(Dummy *o)
{
    Rail *rail = o->setup->rail;

    o->flags.bits.hidden = rail->mode == 2;
    if (o->flags.word & 0x20) {
        o->flags.word |= 0x800;
        return;
    }
    o->flags.word &= ~0x800;
    o->flags.word |= 0x40;
    o->color = MakeColor(255, 255, 255, func_1F42D0(rail->alpha + 0.5f));
    State *state = o->state;

    switch (o->mode) {
    case 1:
        o->timer -= 1.0f;
        if (o->timer < 0.0f)
            func_1C7EC0(o, 3);
        break;
    case 2:
        if (func_07D0E8(o, 0)) {
            if (state->previous == 5 || state->previous == 7)
                func_1C7EC0(o, state->previous);
            else
                func_1C7EC0(o, 1);
        }
        break;
    case 3: {
        float time = func_07D0C0(o);

        if (0.7f <= time && time <= 0.8333333f)
            o->window = 2;
        else if (0.4f <= time && time <= 0.53333336f)
            o->window = 1;
        else
            o->window = 0;
        o->timer -= 1.0f;
        if (o->timer < 0.0f && func_07D0E8(o, 0))
            func_1C7EC0(o, 1);
        break;
    }
    case 5: {
        int steps = (int)(D_001F829C * 59.99880218505859f);
        int limit = 2;

        Spring(&state->offset, &state->speed, 0.10000001f, D_00232A08.x, D_00232A08.y, D_00232A08.z, *Min(&steps, &limit));
        if (state->offset > o->timer) {
            Move(&o->matrix.pos, &state->direction, o->timer);
            func_1C7EC0(o, 6);
        } else {
            Move(&o->matrix.pos, &state->direction, state->offset);
            o->timer -= state->offset;
        }
        Register(&state->proxy);
        Place(&state->member, o, &D_002329E8);
        break;
    }
    case 7:
        func_013CB8(o, &state->turn_speed, &state->direction, D_002329F8);
        if (Dot(&o->matrix.forward, &state->direction) > 0.99f)
            func_1C7EC0(o, 1);
        Place(&state->member, o, &D_002329E8);
        break;
    }
}
