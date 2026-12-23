/* RAC5 role
 * Symbol: func_075AC0
 * Name: UpdateDomeRings
 * Kind: descriptive
 * Subsystem: Effects / Area effects
 * Confidence: medium
 * Behavior: Moves the rings of a dome effect along its direction and changes
 *   each ring's height up to 1 or down to 0. The width follows from the
 *   height, so that the rings form a half sphere, with a minimum width.
 *   Finished rings are removed from the list, and all of them when the owner
 *   has one of the flags 2 or 4.
 * Evidence: The width is the square root of the squared radius minus the
 *   squared height part, and it is only computed inside the radius around the
 *   owner. The list's first index and count are written back at the end. Which
 *   weapon makes the dome is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x075AC0, LEVEL_02.REL + 0x07C3A8,
 *   LEVEL_03.REL + 0x0758B0 and 10 more placements of this source; 13 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x075AC0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    float height;
    float height_step;
    float width;
    unsigned char sinking;
    char pad_19[3];
} Ring;

typedef struct {
    char pad_00[8];
    Ring *rings;
    unsigned short first;
    unsigned short count;
} RingList;

typedef struct {
    char pad_00[8];
    float width_min;
    float speed;
    float radius;
} Setup;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x28];
    unsigned int flags;
} Owner;

typedef struct {
    char pad_00[0x14];
    const Setup *setup;
    Vec3 direction;
    char pad_24[0x18];
    const Owner *owner;
} Effect;

extern float fabsf(float value);
extern float sqrtf(float value);

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ void AddTo(Vec3 *out, const Vec3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ long IsZero(float value, float tolerance)
{
    unsigned char zero = fabsf(value) <= tolerance;

    return zero;
}

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ void Remove(Ring **ring, Ring **first, Ring **end)
{
    if (*ring == *first) {
        (*first)++;
        *ring = *first;
    } else {
        (*end)--;
        **ring = **end;
    }
}

void func_075AC0(RingList *list, const Effect *effect)
{
    Ring *first = list->rings + list->first;
    Ring *end = first + list->count;
    Ring *ring = first;
    const Setup *setup = effect->setup;

    do {
        Vec3 step;
        Vec3 delta;
        float width;

        if (effect->owner->flags & 6) {
            Remove(&ring, &first, &end);
            continue;
        }
        Scale(&step, &effect->direction, setup->speed * 0.033333335f);
        AddTo(&ring->position, &step);
        Subtract(&delta, &ring->position, &effect->owner->position);
        width = ring->width;
        if (LengthSquared(&delta) <= setup->radius * setup->radius) {
            if (ring->sinking) {
                ring->height -= ring->height_step;
                if (ring->height < 0.0f) {
                    ring->height = 0.0f;
                    ring->sinking = 0;
                    ring++;
                    continue;
                }
            } else {
                ring->height += ring->height_step;
                if (ring->height > 1.0f) {
                    Remove(&ring, &first, &end);
                    continue;
                }
            }
            if (!IsZero(setup->radius, 0.00001f)) {
                float height = ring->height * setup->radius;

                width = setup->radius * setup->radius - height * height;
                width = Sqrt(width);
                if (width < setup->width_min)
                    width = setup->width_min;
            }
        } else if (!ring->sinking) {
            Remove(&ring, &first, &end);
            continue;
        }
        ring->width = width;
        ring++;
    } while (ring != end);
    list->count = end - first;
    list->first = first - list->rings;
}
