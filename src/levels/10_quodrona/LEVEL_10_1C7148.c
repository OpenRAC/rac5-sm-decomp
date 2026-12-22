/* RAC5 role
 * Symbol: func_1C7148
 * Name: TrainingDummy::activate
 * Kind: recovered
 * Subsystem: Quodrona / Training dummy
 * Confidence: high
 * Behavior: Activates a training dummy. It fails when the setup has no group
 *   or no settings, or when a path does not have exactly two points. It hooks
 *   a callback to the two triggers, places the dummy on the first path point,
 *   stores the flat unit direction and the length of the path, and turns the
 *   dummy along it. It then stores the scaled matrix and its inverse in a
 *   member record, adds that record to the group, sets the object flags,
 *   registers the collision proxy in its grid, and enters mode 0. Returns 1.
 * Evidence: config/levels/class_callbacks.tsv gives TrainingDummy activate
 *   at LEVEL_10 0x1C7148. func_125190 builds two axes from a forward vector,
 *   func_1224C0 inverts a matrix, func_013190 fills the proxy bounds,
 *   func_0955E0 inserts a proxy into a grid and func_1C7EC0 changes the mode
 *   of the dummy. What func_1C7DE8 does when a trigger fires is not
 *   established here.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1C7148; one complete USA placement
 */

/* LEVEL_10.REL:0x1C7148 */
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

typedef struct Hooks {
    char pad00[0xDC];
    void (*update)(Dummy *o);
} Hooks;

typedef struct Path {
    char pad00[4];
    Vec4 *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct Member {
    int w00;
    Matrix matrix;
    Matrix inverse;
} Member;

typedef struct Group {
    char pad00[0x45];
    unsigned char count;
    char pad46[0xE];
    Member **members;
} Group;

typedef struct Setup {
    Group *group;
    Path *path;
    void *trigger;
    void *second_trigger;
    void *settings;
} Setup;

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
    char padA8[4];
    unsigned char active;
    char padAD[0xB];
    Vec2 direction;
    float length;
} State;

struct Dummy {
    Matrix matrix;
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[2];
    Hooks *hooks;
    char pad4C[8];
    Setup *setup;
    State *state;
    char pad5C[8];
    int flags;
    char pad68[0x10];
    unsigned int kind_flags;
};

typedef struct Grid {
    char pad00[0x68];
} Grid;

extern Vec3 D_00220E08;
extern Vec3 D_002329E8;
extern Grid D_00238AF8[];

extern float sqrtf(float x);
extern void func_16D060(void *trigger, Dummy *o, void (*callback)(Dummy *o));
extern void func_1C7DE8(Dummy *o);
extern void func_1C80F8(Dummy *o);
extern void func_125190(Vec4 *right, Vec4 *up, Vec4 *forward, Vec3 *reference);
extern void func_013190(Proxy *proxy, Dummy *o, int mode, int flags);
extern int func_1224C0(Matrix *out, Matrix *in);
extern void func_0955E0(Grid *grid, Proxy *proxy, Vec3 *low, Vec3 *high, unsigned int flags);
extern void func_1C7EC0(Dummy *o, int mode);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec4 *to, Vec4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ void Copy4(Vec4 *to, Vec4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    to->w = from->w;
}

static __inline__ void Offset(Vec2 *out, Vec4 *to, Vec4 *from)
{
    out->x = to->x - from->x;
    out->z = to->z - from->z;
}

static __inline__ void SetFlat(Vec4 *out, Vec2 *v)
{
    out->x = v->x;
    out->z = v->z;
}

static __inline__ float Normalize(Vec2 *v)
{
    float len = Sqrt(v->x * v->x + v->z * v->z);
    float scale = 1.0f / len;

    v->x = scale * v->x;
    v->z = scale * v->z;
    return len;
}

static __inline__ void Orient(Matrix *out, Vec4 *forward, Vec3 *up)
{
    func_125190(&out->right, &out->up, forward, up);
    Copy(&out->forward, forward);
}

static __inline__ void Scale(Vec4 *out, Vec4 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void ClearW(Matrix *m)
{
    m->pos.w = 1.0f;
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
}

static __inline__ void Init(Member *member, Dummy *o, Vec3 *size)
{
    ClearW(&member->matrix);
    Scale(&member->matrix.right, &o->matrix.right, size->x);
    Scale(&member->matrix.up, &o->matrix.up, size->y);
    Scale(&member->matrix.forward, &o->matrix.forward, size->z);
    Copy4(&member->matrix.pos, &o->matrix.pos);
    func_1224C0(&member->inverse, &member->matrix);
}

static __inline__ void Join(Group *group, Member *member)
{
    Member **slot = group->members + group->count;

    *slot = member;
    group->count++;
}

static __inline__ void Add(Vec3 *d, Vec3 *a, Vec4 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ unsigned int ProxyFlags(Dummy *o)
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
    if (((unsigned int)o->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static __inline__ void Link(Proxy *proxy, int grid, Vec3 *low, Vec3 *high, unsigned int flags)
{
    proxy->grid = grid;
    func_0955E0(&D_00238AF8[grid], proxy, low, high, flags);
}

static __inline__ void Register(Proxy *proxy)
{
    Dummy *owner = proxy->owner;
    Vec3 low;
    Vec3 high;

    Add(&low, &proxy->low, &owner->matrix.pos);
    Add(&high, &proxy->high, &owner->matrix.pos);
    Link(proxy, proxy->next_grid, &low, &high, ProxyFlags(owner) | proxy->flags);
}

int func_1C7148(Dummy *o)
{
    Setup *setup = o->setup;
    State *state = o->state;
    Path *path;

    if (setup->group == 0)
        return 0;
    if (setup->settings == 0)
        return 0;
    if (setup->trigger != 0)
        func_16D060(setup->trigger, o, func_1C7DE8);
    if (setup->second_trigger != 0)
        func_16D060(setup->second_trigger, o, func_1C7DE8);
    path = setup->path;
    if (path != 0) {
        if (path->count != 2)
            return 0;
        Copy(&o->matrix.pos, &path->points[0]);
        Offset(&state->direction, &path->points[1], &path->points[0]);
        state->length = Normalize(&state->direction);
        SetFlat(&o->matrix.forward, &state->direction);
        o->matrix.forward.y = 0.0f;
        Orient(&o->matrix, &o->matrix.forward, &D_00220E08);
        func_013190(&state->proxy, o, 1, 0x10);
    } else {
        func_013190(&state->proxy, o, 2, 0x10);
    }
    o->hooks->update = func_1C80F8;
    state->active = 0;
    Init(&state->member, o, &D_002329E8);
    Join(setup->group, &state->member);
    o->kind_flags = (o->kind_flags & 0xFFF0FFFF) | 0x20000;
    o->flags &= ~0x10;
    o->flags &= ~0x20;
    o->flags |= 0x400;
    Register(&state->proxy);
    o->mode = 255;
    func_1C7EC0(o, 0);
    return 1;
}
