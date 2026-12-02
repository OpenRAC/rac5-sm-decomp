/* USA LEVEL_01.REL:0x1820C0, measured with the pinned compiler.
 * 1208 of 1264 bytes, 314 differing words, first at +0x00.
 * Recover the sweep and ray scratch lifetimes and the first cosf call schedule.
 */
typedef struct Vector {
    float x, y, z, w;
} Vector;

typedef struct Matrix {
    Vector basis[3];
    Vector translation;
} Matrix;

typedef struct SweepHit {
    float data[5];
    int flags[3];
} SweepHit;

typedef struct RayHit {
    short prefix[6];
    unsigned short flags;
    short details[5];
} RayHit;

extern Vector D_00222988;
extern Matrix D_00222998;

extern void func_125C08(Vector *, Matrix *, Vector *);
extern void func_125D40(Vector *, Matrix *, Vector *);
extern void func_125E78(Vector *, Matrix *, Vector *);
extern void func_126EB0(Vector *, Matrix *, Vector *, int);
extern void func_126B10(Vector *, Matrix *, Vector *, int);
extern void func_1265C8(float *, float *, Vector *);
extern int func_01FBA8(Vector *, Vector *, Vector *, Vector *, float *,
                        SweepHit *, Vector *, int, int, int, float);
extern int func_020CE0(float, float *, RayHit *, Vector *, Vector *, int, int, int);
extern float cosf(float);
extern float sqrtf(float);

static __inline__ float length_squared(const Vector *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void scale(Vector *v, float mul)
{
    v->x *= mul;
    v->y *= mul;
    v->z *= mul;
}

static __inline__ float limit_angle(float angle, float limit)
{
    float twice_limit = 2.0f * limit;

    angle = (angle - limit) + __builtin_fabsf(angle + limit);
    return ((angle + twice_limit) - __builtin_fabsf(twice_limit - angle)) * 0.25f;
}

int func_1820C0(Matrix *matrix, int test_only, float *out_heading, float *out_pitch,
                float heading, float pitch)
{
    Vector direction, local, translated, world;
    Vector adjusted, contact, separation, scratch;
    SweepHit sweep;
    float distance;
    float heading_cos = cosf(heading);
    float heading_sin = sqrtf(1.0f - heading_cos * heading_cos);
    float pitch_cos;
    float pitch_sin;
    int hit;

    if (heading < 0.0f)
        heading_sin = -heading_sin;
    pitch_cos = cosf(pitch);
    pitch_sin = sqrtf(1.0f - pitch_cos * pitch_cos);
    if (pitch < 0.0f)
        pitch_sin = -pitch_sin;

    direction.x = pitch_cos * heading_sin;
    direction.y = -pitch_sin;
    direction.z = pitch_cos * heading_cos;
    func_125C08(&local, &D_00222998, &direction);
    scale(&local, 0x1.d80a68p-1f);
    translated.x = D_00222988.x + local.x;
    translated.y = D_00222988.y + local.y;
    translated.z = D_00222988.z + local.z;
    func_125E78(&world, matrix, &translated);

    hit = func_01FBA8(&adjusted, &contact, &separation, &scratch, &distance,
                      &sweep, &world, 0x4868, 0x4000, 0, 0.4f);

    if (test_only) {
        Vector ray_origin, ray_dir;
        RayHit ray;
        float limit;
        float hit_distance;

        if (hit && distance - 0.4f > 0x1.47ae16p-4f)
            return 1;

        func_125D40(&ray_dir, matrix, &local);
        limit = sqrtf(length_squared(&ray_dir));
        ray_origin.x = world.x - ray_dir.x;
        ray_origin.y = world.y - ray_dir.y;
        ray_origin.z = world.z - ray_dir.z;
        scale(&ray_dir, 1.0f / limit);
        return func_020CE0(limit, &hit_distance, &ray, &ray_origin, &ray_dir, 0x4868, 0x4000, 0);
    }

    if (hit) {
        Vector corrected, relative, local_dir;
        float length;

        func_126EB0(&corrected, matrix, &adjusted, 0);
        relative.x = corrected.x - D_00222988.x;
        relative.y = corrected.y - D_00222988.y;
        relative.z = corrected.z - D_00222988.z;
        func_126B10(&local_dir, &D_00222998, &relative, 0);
        length = length_squared(&local_dir);
        if (!(length < 0x1p-22f)) {
            scale(&local_dir, 1.0f / sqrtf(length));
            func_1265C8(&heading, &pitch, &local_dir);
            heading = limit_angle(heading, 0x1.0c1524p+0f);
            pitch = limit_angle(pitch, 0x1.d0ad2ep-2f);
        }
    }

    *out_heading = heading;
    *out_pitch = pitch;
    return hit;
}
