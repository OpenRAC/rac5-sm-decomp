/* USA LEVEL_22:0x10E580. Tests the rider's distance from the object's
 * forward face and probes for a nearby surface before activating it.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Vec4;
typedef struct {
    Vec3 points[2];
    char pad18[0x53];
    unsigned char reverse;
} State;
typedef struct {
    Vec4 right, forward, up, position;
    char pad40[5];
    unsigned char mode;
    char pad46[0x12];
    State *state;
} Obj;
typedef struct { char pad00[0x30]; Vec4 position; } Rider;
typedef struct {
    Vec3 normal;
    unsigned short surface, material;
    Obj *contact;
    unsigned int kind;
} Probe;

extern Rider D_00186D40;
extern int func_057DD8(void);
extern int func_01C140(float *, Probe *, const Vec3 *, const Vec3 *, int, int, Obj *, float);
extern void func_055488(void);
extern void func_10E2E0(Obj *, unsigned char, int);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float f)
{
    out->x = v->x * f;
    out->y = v->y * f;
    out->z = v->z * f;
}

void func_10E580(Obj *obj)
{
    State *state = obj->state;
    Vec3 *forward = &obj->forward.xyz;
    Vec3 *pos = &obj->position.xyz;
    Vec3 direction, delta, along, cross, projected;
    float factor, radius, distance, reach;
    unsigned int start, end;

    if (!func_057DD8())
        return;
    start = state->reverse != 0;
    end = !start;
    direction.x = state->points[end].x - state->points[start].x;
    direction.y = state->points[end].y - state->points[start].y;
    direction.z = state->points[end].z - state->points[start].z;
    if (!(0.0f <= Dot(&direction, forward)))
        return;

    delta.x = D_00186D40.position.xyz.x - pos->x;
    delta.y = D_00186D40.position.xyz.y - pos->y;
    delta.z = D_00186D40.position.xyz.z - pos->z;
    factor = Dot(forward, &delta) / Dot(forward, forward);
    Scale(&along, forward, factor);
    cross.x = delta.x - along.x;
    cross.y = delta.y - along.y;
    cross.z = delta.z - along.z;
    factor = Dot(&obj->up.xyz, &cross) / Dot(&obj->up.xyz, &obj->up.xyz);
    Scale(&projected, &obj->up.xyz, factor);
    radius = __builtin_sqrtf(Dot(&obj->right.xyz, &obj->right.xyz)) * 3.5f;
    factor = Dot(&obj->right.xyz, &cross) / Dot(&obj->right.xyz, &obj->right.xyz);
    if (Dot(&projected, &projected) <= radius * radius) {
        Scale(&projected, &obj->right.xyz, factor);
        if (Dot(&projected, &projected) <= radius * radius) {
            distance = __builtin_sqrtf(Dot(&along, &along));
            reach = __builtin_sqrtf(Dot(forward, forward)) * 12.0f;
            if (!(distance < reach)) {
                Vec3 point;
                Probe result __attribute__((aligned(16)));
                float hit = -1.0f;
                point.x = pos->x + forward->x * 12.0f;
                point.y = pos->y + forward->y * 12.0f;
                point.z = pos->z + forward->z * 12.0f;
                if (func_01C140(&hit, &result, &point, forward, 0x78, 0, obj, 10.0f)
                        && hit < 1.5f && distance < reach + hit) {
                    func_055488();
                    func_10E2E0(obj, obj->mode, 1);
                }
            }
        }
    }
}

/* Local comparison with gnu-ee-trial-divpad.
 * LEVEL_22 1116/1132 bytes, 275 differing words, first at +0x0.
 * LEVEL_23 1116/1132 bytes, 276 differing words, first at +0x0.
 * Reopening condition
 * Use the probed record layout to recover projected-vector branching and
 * compare the first FP fallback in both modules.
 */
