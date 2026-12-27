/* RAC5 role
 * Symbol: func_1810E8
 * Name: UpdateMagnaPlatform
 * Kind: descriptive
 * Subsystem: Moving platforms
 * Confidence: high
 * Behavior: Updates a Magna Platform each frame. The platform wakes up when
 *   the hero comes within a set distance. In its first step it turns by half a
 *   turn around its forward axis; in the second it waits in two areas of its
 *   path until all twelve object slots of the area are empty; at path point 22
 *   it turns by another half turn and makes the hero let go of it. While it
 *   may move it follows its path. When the hero stands on it, his ground
 *   direction, orientation and position shift follow the platform, and at the
 *   end its entry in the collision tree is refreshed.
 * Evidence: The class table names this method Lvl05MagnaPlatform::update.
 *   The setup and state fields are the ones prepared by LEVEL_05:0x180E60;
 *   D_00220E40 is the hero record and its field at 0x334 is compared with the
 *   platform. func_015198 moves the position along a path, func_0687E8 and
 *   func_0686A8 test and end a hero state. The meaning of the objects in the
 *   two areas and of the hero bit 0x20 at 0xF10 is not established.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x182540
 */

/* LEVEL_05.REL:0x182540 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
} Rotation;

typedef struct {
    void *object;
    char pad04[0x18];
} Slot;

typedef struct {
    char pad00[0x58];
    Slot *slots;
} Group;

typedef struct {
    void *path;
    Group *groups[2];
    void *volumes[2];
} Setup;

typedef struct {
    char pad00[0xC];
    int flag0C;
    int flag10;
    int flag14;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Object Object;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char far;
    Object *owner;
    Vec3 target;
    unsigned char node;
    unsigned char area;
} State;

struct Object {
    Matrix matrix;
    Model *model;
    unsigned char part;
    unsigned char mode;
    unsigned char step;
    char pad47[0xD];
    Setup *setup;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float angle;
};

typedef struct {
    Matrix matrix;
    char pad040[0x2B4];
    Vec4 ground;
    Vec4 slope;
    char pad314[0x20];
    Object *floor;
    char pad338[0x628];
    unsigned long flags;
    char pad968[0x13C];
    Vec4 shift;
    char relative[0x45C];
    unsigned long moves;
} Hero;

typedef struct {
    char pad00[0x68];
} Tree;

extern Tree D_0021B3F8[];
extern Hero D_00220E40;
extern float D_00383770;

extern float sqrtf(float x);
extern void func_003718(int a, int b, float x, float y);
extern int func_015198(Vec4 *position, Vec3 *target, void *path, unsigned char *node, int closed, float *progress,
                       float step, float scale);
extern void func_0686A8(Hero *hero, int flag);
extern int func_0687E8(Hero *hero);
extern int func_07F460(Vec4 *low, Vec4 *high, Object *object);
extern int func_082088(void *volume, const Vec4 *point);
extern void func_085740(int value);
extern void func_092968(Tree *tree, State *state, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_092F50(Tree *tree, unsigned int handle);
extern void func_11FD58(Rotation *out, const Vec4 *axis, float angle);
extern void func_1209C0(void *out, const Matrix *a, const Object *b);
extern void func_121498(Object *out, const Object *in, const Rotation *rotation);
extern void func_121BA8(Vec4 *out, const Matrix *matrix, const Vec4 *in);
extern void func_122278(Matrix *out, const Matrix *in, int mode);

static __inline__ Hero *GetHero(void)
{
    return &D_00220E40;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float DistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddTo(Vec4 *out, const Vec4 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float scale = 1.0f / Sqrt(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ const float *Smaller(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ int IsNear(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

static __inline__ void Align(Object *object)
{
    Normalize(&object->matrix.forward);
    Cross(&object->matrix.right, &object->matrix.up, &object->matrix.forward);
    object->matrix.right.w = 0.0f;
    Normalize(&object->matrix.right);
    Cross(&object->matrix.up, &object->matrix.forward, &object->matrix.right);
    object->matrix.up.w = 0.0f;
}

static __inline__ int CountObjects(const Group *group)
{
    const Slot *slots = group->slots;
    int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (slots[i].object != 0)
            count++;
    }
    return count;
}

static __inline__ unsigned int NodeFlags(const Object *object)
{
    const Part *part = &object->model->parts[object->part];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (part->flag0C == 0)
        flags = plain;
    if (part->flag10 != 0)
        flags |= 0x100;
    if (part->flag14 != 0)
        flags |= 0x200;
    if (object->model->kind == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsFar(const Vec4 *low, const Vec4 *high)
{
    float x = high->x - low->x;
    float z = high->z - low->z;

    if (x > 8.0f || z > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Release(Tree *tree, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_092F50(tree, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ void Relink(State *state, Vec4 *low, int far, Vec4 *high, unsigned int flags)
{
    Release(&D_0021B3F8[state->far], &state->handle);
    state->far = far;
    func_092968(&D_0021B3F8[far], state, low, high, flags);
}

static __inline__ void Refresh(State *state, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07F460(&low, &high, state->owner) != 0) {
        Relink(state, &low, IsFar(&low, &high), &high, flags);
    } else {
        Release(&D_0021B3F8[state->far], &state->handle);
    }
}

void func_1810E8(Object *object)
{
    Setup *setup = object->setup;
    State *state = object->state;

    if (object->mode == 0) {
        if (DistanceSquared(&GetHero()->matrix.position, &object->matrix.position) <= D_00383770) {
            object->mode = 1;
            func_085740(0);
        }
    } else if (object->mode == 1) {
        Hero *hero = &D_00220E40;
        Vec4 local;
        Matrix inverse;
        int moving = 1;
        float zero = 0.0f;

        hero->flags |= 0x80000000000000UL;
        func_122278(&inverse, &object->matrix, 0);
        inverse.right.w = inverse.up.w = inverse.forward.w = zero;
        inverse.position.w = 1.0f;
        func_121BA8(&local, &inverse, &hero->matrix.position);
        if (object->step == 0)
            object->step = 1;
        if (object->step == 1) {
            {
                float left = 3.1415927410125732f - object->angle;
                float step = (0.025000002f * STEP);
                float angle = *Smaller(&step, &left);

                object->angle += step;
                {
                    Rotation spin;

                    func_11FD58(&spin, &object->matrix.forward, angle);
                    func_121498(object, object, &spin);
                }
            }
            Align(object);
            if (object->angle >= 3.1415927410125732f) {
                func_085740(2);
                object->step = 2;
            }
        } else if (object->step == 2) {
            if (state->area >= 2) {
                if (state->node == 22) {
                    object->step = 3;
                    object->angle = zero;
                }
            } else {
                Group *group = setup->groups[state->area];

                if (func_082088(setup->volumes[state->area], &hero->matrix.position)) {
                    if (CountObjects(group) == 0)
                        state->area++;
                    else
                        moving = 0;
                }
            }
        } else if (object->step == 3) {
            {
                float left = 3.1415927410125732f - object->angle;
                float step = (0.025000002f * STEP);
                float angle = *Smaller(&step, &left);

                object->angle += step;
                {
                    Rotation spin;

                    func_11FD58(&spin, &object->matrix.forward, angle);
                    func_121498(object, object, &spin);
                }
            }
            Align(object);
            if (object->angle >= 3.1415927410125732f) {
                object->step = 4;
                D_00220E40.moves &= ~0x20UL;
            } else {
                D_00220E40.moves |= 0x20;
                if (func_0687E8(&D_00220E40))
                    func_0686A8(&D_00220E40, 1);
            }
        }
        if (moving) {
            if (func_015198(&object->matrix.position, &state->target, setup->path, &state->node, 1, 0, 0.12f,
                            1.1f)
                && (unsigned char)IsNear(object->matrix.up.y, 1.0f))
                object->flags |= 0x10;
        }
        if (hero->floor == object) {
            {
                Vec4 point;
                Vec4 delta;

                Copy(&hero->ground, &object->matrix.up);
                Copy(&hero->slope, &object->matrix.up);
                Copy(&hero->matrix.up, &object->matrix.up);
                Cross(&hero->matrix.right, &hero->matrix.up, &object->matrix.forward);
                Normalize(&hero->matrix.right);
                Cross(&hero->matrix.forward, &hero->matrix.right, &hero->matrix.up);
                func_121BA8(&point, &object->matrix, &local);
                Subtract(&delta, &point, &hero->matrix.position);
                AddTo(&hero->shift, &delta);
                func_1209C0(hero->relative, &inverse, object);
            }
        }
        Refresh(state, NodeFlags(object) | 0x1000);
        func_003718(1000, 0, -0.1f, 0.12f);
    }
}
