/* RAC5 role
 * Symbol: func_167CD8
 * Name: StrikeAlongSegment
 * Kind: descriptive
 * Subsystem: Combat / Melee probe
 * Confidence: medium
 * Behavior: Moves a probe from a start point to an end point in steps of
 *   twice the radius D_002E5B28. At each step it gathers up to eight nearby
 *   objects, skips the two objects stored in the source's state and those
 *   without a hit callback, and takes the one whose raised center is closest
 *   to the start. It then calls that object's hit callback with the direction
 *   toward the source and the amount 25, and returns 1. It returns 0 when the
 *   end is reached without a hit.
 * Evidence: func_01A758 fills an object array around a position with a
 *   radius, the callback at offset 0x20 of the class receives target, start
 *   point, unit normal and source, and the height comes from the class part of
 *   the object.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x167CD8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x167CD8 */
typedef struct Object Object;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec;

typedef struct {
    char pad_00[0x28];
    float height;
    char pad_2C[8];
} ClassPart;

typedef struct {
    char pad_00[4];
    ClassPart *parts;
    char pad_08[0x18];
    int (*hit)(Object *target, int a, int b, Vec *origin, Vec *normal, Object *source, float amount);
} Class;

typedef struct {
    char pad_00[4];
    Object *owner;
    Object *ignored;
} State;

struct Object {
    char pad_00[0x30];
    Vec position;
    Class *class_info;
    unsigned char part;
    char pad_45[0x13];
    State *state;
};

extern float D_002E5B28;
extern float sqrtf(float x);
extern unsigned int func_01A758(Object **out, int capacity, float *center, int mask, int kinds, int options, int mode, float radius);

static __inline__ void Subtract(Vec *d, Vec *a, Vec *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void CopyVec3(Vec *d, Vec *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void AddScaled(Vec *d, Vec *s, float scale)
{
    d->x = d->x + s->x * scale;
    d->y = d->y + s->y * scale;
    d->z = d->z + s->z * scale;
}

static __inline__ float LengthSquared(Vec *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Normalize(Vec *v)
{
    float square;
    float length;
    float inverse;

    square = LengthSquared(v);
    if (square < 2.3841858e-7f)
        return 0.0f;
    length = sqrtf(square);
    inverse = 1.0f / length;
    v->x = v->x * inverse;
    v->y = v->y * inverse;
    v->z = v->z * inverse;
    return length;
}

int func_167CD8(Object *object, Vec origin, Vec destination)
{
    Object *found[8];
    Vec direction;
    Vec center;
    Vec offset;
    Vec position;
    Vec normal;
    State *state;
    float remaining;
    float advance;
    unsigned int count;

    state = object->state;
    Subtract(&direction, &destination, &origin);
    remaining = Normalize(&direction);
    CopyVec3(&center, &origin);
    while (remaining > 0.0f) {
        count = func_01A758(found, 8, &center.x, 0x29, 1, 0x836, 1, D_002E5B28);
        if (count != 0) {
            unsigned int i;
            float nearest;
            float square;
            Object *target;

            nearest = 100000.0f;
            target = 0;
            for (i = 0; i < count; i++) {
                if (found[i] == state->owner || found[i] == state->ignored)
                    continue;
                if (found[i]->class_info->hit == 0)
                    continue;
                CopyVec3(&position, &found[i]->position);
                if (found[i]->class_info != 0)
                    position.y += found[i]->class_info->parts[found[i]->part].height;
                Subtract(&offset, &position, &origin);
                square = LengthSquared(&offset);
                if (square < nearest) {
                    target = found[i];
                    nearest = square;
                }
            }
            if (target != 0) {
                if (target->class_info->hit != 0) {
                    Subtract(&normal, &object->position, &origin);
                    Normalize(&normal);
                    target->class_info->hit(target, 1, 1, &origin, &normal, object, 25.0f);
                }
                return 1;
            }
        }
        advance = D_002E5B28 + D_002E5B28;
        AddScaled(&center, &direction, advance);
        remaining -= advance;
    }
    return 0;
}
