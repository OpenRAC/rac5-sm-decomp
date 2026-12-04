/* USA LEVEL_16:0x044F90. Resolve a stepped sweep and constrain position along the sweep axis.
 *
 * The retained default build is 824 of 864 bytes. The first difference is the
 * entry stack frame. Revisit the sweep and installed filter contracts before
 * changing the two-stage projection and contact response.
 * The LEVEL_16 link differs in 215 words, starting at +0x0.
 */
typedef struct Vec {
    float x, y, z;
} Vec;

typedef struct Sweep {
    Vec center;
    float radius;
} Sweep;

typedef struct Object {
    char pad00[0x30];
    Vec position;
    char pad3C[0x100 - 0x3C];
    short kind;
    char pad102[0x168 - 0x102];
    void *support;
    char pad16C[0x278 - 0x16C];
    Vec previous_position;
    char pad284[0x2DC - 0x284];
    float height_a;
    float height_b;
    unsigned int contact;
    char pad2E8[0x2F4 - 0x2E8];
    Vec axis;
    char pad300[0xFE8 - 0x300];
    void (*filter)(Sweep *);
} Object;

extern int func_034DC0(char *object);
extern void func_01D6B8(Sweep *sweep, int mask, int mode, float radius);

static __inline__ void Scale(Vec *out, const Vec *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void Add(Vec *out, const Vec *a, const Vec *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(Vec *out, const Vec *a, const Vec *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const Vec *a, const Vec *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_044F90(Object *object, int mask, int mode, float reach, float radius, float supported_extra)
{
    Sweep sweep;
    Vec displacement;
    Vec step;
    Vec projected_start;
    Vec projected_end;
    float start_along_axis;
    float end_along_axis;
    int steps;

    sweep.center = object->position;
    Scale(&displacement, &object->axis, reach);
    Add(&sweep.center, &sweep.center, &displacement);
    sweep.radius = radius;
    if (func_034DC0((char *)object) == 0 && object->support)
        sweep.radius += supported_extra;

    Sub(&displacement, &object->position, &object->previous_position);
    Sub(&sweep.center, &sweep.center, &displacement);
    Scale(&step, &displacement, 0.5f);
    steps = 2;
    do {
        Add(&sweep.center, &sweep.center, &step);
        func_01D6B8(&sweep, mask, mode, sweep.radius);
    } while (--steps != 0);
    if (object->filter)
        object->filter(&sweep);

    end_along_axis = Dot(&sweep.center, &object->axis);
    start_along_axis = Dot(&object->position, &object->axis);
    Scale(&projected_end, &object->axis, end_along_axis);
    Scale(&projected_start, &object->axis, start_along_axis);
    Sub(&object->position, &sweep.center, &projected_end);

    if (object->kind != 0x1B) {
        float resolved = end_along_axis - reach;

        if (object->support || !(start_along_axis < resolved)) {
            Scale(&projected_end, &object->axis, resolved);
            Add(&object->position, &object->position, &projected_end);
            if (!object->support) {
                object->contact = 0;
                object->height_a = object->height_b = object->position.y;
            }
            return;
        }
    }
    Add(&object->position, &object->position, &projected_start);
}
