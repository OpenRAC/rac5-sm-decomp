/* USA LEVEL_16:0x164C78. Probe along a segment and deliver a hit to the closest eligible object.
 *
 * The default build is 1000 of 1052 bytes and first differs at +0x8. Revisit
 * the scope of the normalization temporaries and verify how the gather
 * helper receives its radius before replacing either sqrtf call.
 */
typedef struct Object Object;

typedef struct Vec {
    float x, y, z, w;
} Vec;

typedef struct ClassPart {
    char pad0[0x28];
    float height;
    char pad2C[8];
} ClassPart;

typedef struct Class {
    char pad0[4];
    ClassPart *parts;
    char pad8[0x18];
    int (*hit)(Object *, int, int, const Vec *, const Vec *, Object *, float);
} Class;

typedef struct State {
    char pad0[4];
    Object *excluded_a;
    Object *excluded_b;
} State;

struct Object {
    char pad0[0x30];
    Vec position;
    Class *class_info;
    unsigned char part_index;
    char pad45[0x13];
    State *state;
};

extern float D_002E5490;
extern float sqrtf(float);
extern unsigned int func_01AA58(Object **out, int capacity, float *center,
                               int mask, int kinds, int options, int mode, float radius);

static __inline__ void Sub(Vec *out, const Vec *a, const Vec *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const Vec *v)
{
    return (v->x * v->x + v->y * v->y) + v->z * v->z;
}

static __inline__ void Scale(Vec *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

int func_164C78(Object *object, const Vec *start, const Vec *end)
{
    Vec origin = *start;
    Vec destination = *end;
    Object *found[8];
    Vec direction;
    Vec center;
    Vec offset;
    Vec position;
    Vec normal;
    State *state = object->state;
    float remaining;
    float square;

    Sub(&direction, &destination, &origin);
    square = LengthSquared(&direction);
    if (square < 2.384185791015625e-7f) {
        remaining = 0.0f;
    } else {
        remaining = sqrtf(square);
        Scale(&direction, 1.0f / remaining);
    }

    center.x = origin.x;
    center.y = origin.y;
    center.z = origin.z;
    if (0.0f < remaining) {
        do {
            unsigned int count = func_01AA58(found, 8, &center.x, 0x29, 1, 0x836, 1, D_002E5490);
            unsigned int i;
            float nearest = 100000.0f;
            Object *target = 0;
            float advance;

            for (i = 0; i < count; ++i) {
                Object *candidate = found[i];

                if (candidate == state->excluded_a || candidate == state->excluded_b ||
                    !candidate->class_info->hit)
                    continue;
                position.x = candidate->position.x;
                position.y = candidate->position.y;
                position.z = candidate->position.z;
                if (candidate->class_info)
                    position.y += candidate->class_info->parts[candidate->part_index].height;
                Sub(&offset, &position, &origin);
                square = LengthSquared(&offset);
                if (square < nearest) {
                    nearest = square;
                    target = candidate;
                }
            }
            if (target) {
                if (target->class_info->hit) {
                    Sub(&normal, &object->position, &origin);
                    square = LengthSquared(&normal);
                    if (!(square < 2.384185791015625e-7f))
                        Scale(&normal, 1.0f / sqrtf(square));
                    target->class_info->hit(target, 1, 1, &origin, &normal, object, 25.0f);
                }
                return 1;
            }
            advance = D_002E5490 + D_002E5490;
            center.x += direction.x * advance;
            center.y += direction.y * advance;
            center.z += direction.z * advance;
            remaining -= advance;
        } while (0.0f < remaining);
    }
    return 0;
}
