/*
 * USA LEVEL_01.REL 0x151EC8 through 0x1521B0 (exclusive).
 * Pinned -O2 -G0 isolated link: 724 of 744 bytes by size,
 * 179 differing words, first differing word at +0x0.
 * Compare the accepted actor-table iteration and first normalization's
 * register lifetimes before realigning the two named sqrtf sites.
 */
/* Initializes a directed record with a random rotation and variant. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned short mode;
    unsigned char unused[0x26];
    Vec3 position;
    unsigned int field_34;
    unsigned int field_38;
    unsigned char gap_3c[0x0c];
    Vec3 direction;
    unsigned int field_54;
    unsigned int field_58;
    unsigned int variant;
} DirectedRecord;

extern Vec3 D_00217E88;
extern Vec3 D_00235170;
extern int rand(void);
extern float sqrtf(float);
extern float fabsf(float);
extern void func_121A28(Vec3 *, Vec3 *, float, float);

static __inline__ float length_squared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

void func_151EC8(DirectedRecord *record)
{
    Vec3 axis;
    float length;
    float seed, quotient, next;

    record->mode = 3;
    record->field_38 = 0;
    axis.x = D_00235170.x - record->position.x;
    axis.y = D_00235170.y - record->position.y;
    axis.z = D_00235170.z - record->position.z;
    length = length_squared(&axis);
    if (length < 2.384185791015625e-7f)
        axis = D_00217E88;
    else {
        float inv = 1.0f / sqrtf(length);
        axis.x *= inv;
        axis.z *= inv;
        axis.y *= inv;
    }

    record->direction = axis;
    record->direction.y += 0.5f;
    length = length_squared(&record->direction);
    if (length < 2.384185791015625e-7f) {
        record->direction.x = axis.x;
        record->direction.y = axis.y;
        record->direction.z = axis.z;
    } else {
        float inv = 1.0f / sqrtf(length);
        record->direction.x *= inv;
        record->direction.y *= inv;
        record->direction.z *= inv;
    }

    seed = (float)rand();
    quotient = (float)(int)(seed * 7.826379260222893e-6f);
    next = fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
    func_121A28(&record->direction, &record->direction,
                (seed * 4.656612873077393e-10f) * 0.3999999761581421f + 0.5f,
                next * 2.925836239953128e-9f - 3.1415927410125732f);
    record->field_54 = 0;
    record->field_58 = 0;
    record->variant = (unsigned int)rand() % 3;
}
