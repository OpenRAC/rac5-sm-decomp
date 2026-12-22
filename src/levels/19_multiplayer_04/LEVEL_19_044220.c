/* RAC5 role
 * Symbol: func_044220
 * Name: SettleOnGround
 * Kind: descriptive
 * Subsystem: Moby / Ground collision
 * Confidence: high
 * Behavior: Moves a test sphere, placed at a given height above the object
 *   along its up axis, from the previous to the current position in two steps
 *   and resolves collisions at each step. The object takes the resolved
 *   sideways position. Its height along the up axis follows the sphere when
 *   the object is supported or has sunk below it, and stays unchanged
 *   otherwise or for kind 0x1B. When it lands, the air time is cleared and the
 *   landing height is stored twice.
 * Evidence: func_01D210 is the sphere collision query and an optional filter
 *   callback of the object runs after it. func_034150 decides whether the
 *   radius is enlarged for a supported object. The landing branch clears the
 *   word at 0x2E4 and copies the Y position to 0x2DC and 0x2E0. The name of
 *   kind 0x1B is unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x044220; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x044220 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Sphere {
    Vec3 center;
    float radius;
} Sphere;

typedef struct Object {
    char pad_000[0x30];
    Vec3 position_030;
    char pad_03C[0x100 - 0x3C];
    short kind_100;
    char pad_102[0x168 - 0x102];
    void *support_168;
    char pad_16C[0x278 - 0x16C];
    Vec3 previous_278;
    char pad_284[0x2DC - 0x284];
    float height_2DC;
    float height_2E0;
    int air_time_2E4;
    char pad_2E8[0x2F4 - 0x2E8];
    Vec3 up_2F4;
    char pad_300[0xFE8 - 0x300];
    void (*filter_FE8)(Sphere *sphere);
} Object;

extern int func_034150(Object *object);
extern void func_01D210(Sphere *sphere, int mask, int filter, float radius);

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Scale(Vec3 *d, float k, const Vec3 *s)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_044220(Object *object, float reach, float radius, float extra, int mask, int filter)
{
    Sphere sphere;
    Vec3 offset;
    Vec3 motion;
    Vec3 step;
    Vec3 from;
    Vec3 along;
    float current;
    float swept;
    int steps;

    Copy(&sphere.center, &object->position_030);
    Scale(&offset, reach, &object->up_2F4);
    Add(&sphere.center, &sphere.center, &offset);
    sphere.radius = radius;
    if (func_034150(object) == 0 && object->support_168 != 0)
        sphere.radius += extra;

    Subtract(&motion, &object->position_030, &object->previous_278);
    Scale(&step, 0.5f, &motion);
    Subtract(&sphere.center, &sphere.center, &motion);
    for (steps = 2; steps != 0; steps--) {
        Add(&sphere.center, &sphere.center, &step);
        func_01D210(&sphere, mask, filter, sphere.radius);
    }
    if (object->filter_FE8 != 0)
        object->filter_FE8(&sphere);

    swept = Dot(&sphere.center, &object->up_2F4);
    current = Dot(&object->position_030, &object->up_2F4);
    Scale(&along, swept, &object->up_2F4);
    Scale(&from, current, &object->up_2F4);
    Subtract(&object->position_030, &sphere.center, &along);
    if (object->kind_100 == 0x1B) {
        Add(&object->position_030, &object->position_030, &from);
    } else {
        if (object->support_168 != 0) {
            Scale(&along, swept - reach, &object->up_2F4);
            Add(&object->position_030, &object->position_030, &along);
            return;
        }
        if (current < swept - reach) {
            Scale(&along, swept - reach, &object->up_2F4);
            Add(&object->position_030, &object->position_030, &along);
            object->air_time_2E4 = 0;
            object->height_2DC = object->position_030.y;
            object->height_2E0 = object->position_030.y;
            return;
        }
        Add(&object->position_030, &object->position_030, &from);
    }
}
