/* USA LEVEL_03.REL:18F738. Samples random offsets and returns the final position chosen by the effect.
 * Measured with pinned and gnu-ee-trial.
 * LEVEL_03.REL:18F738: 1048/1108 linked bytes,
 * 267 differing words, first difference +0x0.
 * Reopen when the following can be tested. Verify the collision result
 * layout and retry the loop with the observed by-reference sample and hit
 * records.
 */

typedef struct {
    float x, y, z;
} Vec3;

struct Obj {
    char pad00[0x30];
    Vec3 position;
};

struct Hit {
    Vec3 position;
    unsigned short flags;
    unsigned short pad0e;
    char pad10[0x10];
};

extern float D_0024FFC0[];
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int func_020A48(float length, float *distance, struct Hit *hit, Vec3 *start,
                       Vec3 *direction, int flags, int required, int mask);

static __inline__ void RandomDirection(Vec3 *v)
{
    float angle, radial;

    v->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-09f - 3.1415927f;
    v->x = cosf(angle);
    v->y = sqrtf(1.0f - v->x * v->x);
    if (angle < 0.0f)
        v->y = -v->y;
    radial = sqrtf(1.0f - v->z * v->z);
    v->y *= radial;
    v->x *= radial;
}

static __inline__ void Store(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->z = v->z;
    out->y = v->y;
}

void func_18F738(struct Obj *o, Vec3 *out, int trace, Vec3 *hitPoint)
{
    Vec3 direction, sample;
    struct Hit hit;
    float distance = 0.0f;
    unsigned int i;

    for (i = 0; i < 10; i++) {
        RandomDirection(&direction);
        if (trace) {
            float length2;
            sample.x = D_0024FFC0[12] + direction.x * 5.0f;
            sample.y = D_0024FFC0[13] + direction.y * 5.0f;
            sample.z = D_0024FFC0[14] + direction.z * 5.0f;
            direction.x = sample.x - o->position.x;
            direction.y = sample.y - o->position.y;
            direction.z = sample.z - o->position.z;
            length2 = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
            if (!(length2 < 2.384185791015625e-7f)) {
                float inv = 1.0f / sqrtf(length2);
                direction.x *= inv;
                direction.z *= inv;
                direction.y *= inv;
            }
            if (func_020A48(30.0f, &distance, &hit, &o->position, &direction, 0x228, 0x200, 0) &&
                (hit.flags & 2) != 0) {
                if (hitPoint)
                    Store(hitPoint, &hit.position);
                goto output;
            }
        }
    }
    RandomDirection(&direction);
    if (hitPoint)
        Store(hitPoint, &direction);
    distance = 6.0f;
output:
    out->x = o->position.x + direction.x * distance;
    out->y = o->position.y + direction.y * distance;
    out->z = o->position.z + direction.z * distance;
}
