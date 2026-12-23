/* RAC5 role
 * Symbol: func_15B540
 * Name: MP04CowCrate_Step
 * Kind: descriptive
 * Subsystem: Moby / MP04CowCrate
 * Confidence: medium
 * Behavior: Per-frame work of the carried crate for the time step delta. In
 *   state 5 it falls: speed and height change by the tuning record, a ground
 *   hit puts it on the surface and changes to state 3, and a fall below -5
 *   removes it. In state 6 it moves a tenth of the way to the anchor point of
 *   its carrier. Both states enter the object into one of two collision grids
 *   by the size of its box. It then fades the opacity between 0.25 and 1 and
 *   queues two draw callbacks.
 * Evidence: The address lies between the MP04CowCrate callbacks of the class
 *   callback table, and func_15B170 is the state change routine of the same
 *   object. func_01D418 tests a sphere, func_0749E8 fills the two corners of
 *   the box, func_086608 enters a node into the grid table D_001DE578 and
 *   func_08A508 queues a callback. That state 6 means carried is inferred from
 *   the matrix at 0x98.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15B540; one complete USA placement
 */

/* LEVEL_19.REL:0x15B540 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 axes[3];
    Vec3 pos;
    float w;
} Matrix;

typedef struct {
    char pad00[0x0C];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Shape;

typedef struct {
    char pad00[4];
    Shape *shapes;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    char pad00[0x68];
} Pool;

struct Object;

typedef struct State {
    struct State *next;
    char pad04[8];
    unsigned short proxyFlags;
    char pad0E;
    unsigned char large;
    struct Object *owner;
    struct State **previous;
    char pad18[0x40];
    Matrix offset;
    Matrix *carrier;
    char pad9C[8];
    float fallSpeed;
    unsigned char anchor;
    char padA9[3];
    float opacity;
    unsigned char dimmed;
} State;

typedef struct Object {
    Matrix matrix;
    Model *model;
    unsigned char shape;
    unsigned char mode;
    unsigned char started;
    char pad47[0x11];
    State *state;
    char pad5C[8];
    int flags;
    unsigned int color;
} Object;

typedef struct {
    float height;
    float radius;
    float f08;
    float f0C;
    float gravity;
} DropTuning;

typedef void (*RenderCallback)(void *context, int index);

extern DropTuning D_001D61E8;
extern Pool D_001DE578[];

extern "C" int func_13B410(Object *object, int a, void (*done)(Object *), Object *owner);
extern "C" void func_15BAB0(Object *object);
extern "C" int func_01D418(Vec4 *surface, Vec4 *outside, Vec3 *point, int a, int b, float radius);
extern "C" void func_06F9A8(Object *object, int notify);
extern "C" void func_15B170(Object *object, unsigned char state, int quiet);
extern "C" int func_0749E8(Vec4 *low, Vec4 *high, Object *owner);
extern "C" void func_086608(Pool *pool, State *proxy, Vec4 *low, Vec4 *high, unsigned int bits);
extern "C" Vec3 *func_15D140(Matrix *carrier, int index);
extern "C" void func_104488(Matrix *out, Matrix *left, Matrix *right);
extern "C" unsigned int func_197EE0(float value);
extern "C" void func_15BCA8(void *context, int index);
extern "C" void func_08A508(RenderCallback draw, void *context, unsigned int flags, int index);

static inline void Vec3_Copy(Vec3 *r, Vec3 *a)
{
    r->x = a->x;
    r->y = a->y;
    r->z = a->z;
}

static inline void Vec3_Sub(Vec3 *r, Vec3 *a, Vec3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static inline void Vec3_AddScaled(Vec3 *r, Vec3 *a, float s)
{
    r->x += a->x * s;
    r->y += a->y * s;
    r->z += a->z * s;
}

static inline unsigned int ProxyBits(Object *object)
{
    Model *model = object->model;
    Shape *shape = model->shapes + object->shape;
    unsigned int base = object->flags & 0x1420;
    unsigned int bits = base | 1;

    if (shape->w0C)
        bits = base | 0x81;
    if (shape->w10)
        bits |= 0x100;
    if (shape->w14)
        bits |= 0x200;
    if (model->kind == 1)
        bits |= 0x800;
    if (((unsigned int)object->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static inline void Unlink(State *node)
{
    if (node->previous) {
        *node->previous = node->next;
        if (node->next)
            node->next->previous = node->previous;
        node->previous = 0;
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

static inline void Insert(State *node, Vec4 *low, Vec4 *high, unsigned int bits, unsigned int large)
{
    Unlink(node);
    node->large = large;
    func_086608(&D_001DE578[large], node, low, high, bits);
}

static inline void UpdateProxy(State *node, unsigned int bits)
{
    Vec4 low;
    Vec4 high;

    if (func_0749E8(&low, &high, node->owner))
        Insert(node, &low, &high, bits, IsLarge(&low, &high));
    else
        Unlink(node);
}

extern "C" void func_15B540(Object *object, float delta)
{
    State *state = object->state;
    unsigned int i;

    switch (object->mode) {
    case 2:
        if (object->started == 0) {
            if (func_13B410(object, 0, func_15BAB0, object))
                object->started = 1;
        }
        break;
    case 5: {
        Vec3 point;
        Vec4 surface;
        Vec4 outside;
        float height = D_001D61E8.height;
        float radius = D_001D61E8.radius;

        state->fallSpeed += D_001D61E8.gravity;
        object->matrix.pos.y += state->fallSpeed;
        state->proxyFlags |= 8;
        Vec3_Copy(&point, &object->matrix.pos);
        point.y += height;
        if (func_01D418(&surface, &outside, &point, 0x28, 0, radius)) {
            surface.y -= height;
            Vec3_Copy(&object->matrix.pos, (Vec3 *)&surface);
            func_15B170(object, 3, 0);
        } else if (object->matrix.pos.y < -5.0f) {
            func_06F9A8(object, 1);
            return;
        }
        state->proxyFlags &= ~8;
        UpdateProxy(state, ProxyBits(object));
        break;
    }
    case 6:
        if (state->carrier) {
            Vec3 *target = func_15D140(state->carrier, state->anchor);
            Vec3 step;

            Vec3_Sub(&step, target, &state->offset.pos);
            Vec3_AddScaled(&state->offset.pos, &step, 0.1f);
            func_104488(&object->matrix, &state->offset, state->carrier);
            UpdateProxy(state, ProxyBits(object));
        }
        break;
    }

    if (object->flags & 0x20)
        return;

    if (state->dimmed) {
        state->opacity -= 2.0f * delta;
        if (state->opacity < 0.25f)
            state->opacity = 0.25f;
    } else {
        state->opacity += 2.0f * delta;
        if (state->opacity > 1.0f)
            state->opacity = 1.0f;
    }
    if (state->opacity >= 1.0f) {
        object->flags &= ~0x40;
    } else {
        object->flags |= 0x40;
        object->color = (func_197EE0(state->opacity * 255.0f) << 24) | 0xFFFFFF;
    }
    for (i = 0; i < 2; i++)
        func_08A508(func_15BCA8, object, 0, i);
}
