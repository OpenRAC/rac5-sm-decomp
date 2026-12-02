/* USA LEVEL_01:0x1B9240. Updates a linked actor during animation and forwards its saved hook.
 * The GNU EE divpad profile at -O2 -G0 links 1436 of 1524 bytes. LEVEL_01
 * has 365 differing words from +0xC. Revisit the matrix and normalization
 * lifetimes, then qualify the local calls and data at each level.
 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Mat3 {
    float cells[3][3];
} Mat3;

typedef struct Mat34 {
    Vec4 row[3];
} Mat34;

typedef struct Actor Actor;
typedef void (*ActorHook)(Actor *);

typedef struct LinkedRuntime {
    unsigned char reserved_00[0x78];
    Vec3 point;
    float anchor_x;
    float anchor_z;
    float position_bias;
    unsigned char reserved_90[4];
    ActorHook previous_hook;
    unsigned char point_captured;
} LinkedRuntime;

struct Actor {
    Mat34 transform;
    float position[4];
    unsigned char reserved_40[0x18];
    LinkedRuntime *runtime;
    unsigned char reserved_5c[8];
    unsigned int flags;
};

extern Actor *D_00208E6C;
extern const float D_002286F0[3];

extern float func_07CA90(void *actor);
extern void func_07D008(void *actor, float *out, int joint);
extern void func_125E78(float *out, void *transform, const float *point);
extern void func_1240C0(Mat3 *out, float angle);
extern void func_124FC0(Mat34 *out, Mat34 *a, Mat3 *b);
extern void func_0EF930(unsigned int index, float *position);

static __inline__ void translate(Actor *actor, const Vec4 *axis, float delta)
{
    actor->position[0] += axis->x * delta;
    actor->position[1] += axis->y * delta;
    actor->position[2] += axis->z * delta;
}

static __inline__ void scale_basis(Vec4 *row, float scale)
{
    float length_squared = row->x * row->x + row->y * row->y + row->z * row->z;

    if (!(length_squared < 2.384185791015625e-07f)) {
        float multiplier = scale / __builtin_sqrtf(length_squared);

        row->x *= multiplier;
        row->y *= multiplier;
        row->z *= multiplier;
    }
}

void func_1B9240(Actor *actor)
{
    Actor *linked = D_00208E6C;
    LinkedRuntime *runtime;
    float point[3];
    Mat3 rotation;
    float time;

    if (linked == 0 || (linked->flags & 0x20u) != 0) {
        return;
    }
    runtime = linked->runtime;
    time = func_07CA90(actor);
    if (1.16666663f <= time && time <= 1.56666672f) {
        func_07D008(actor, point, 0x38);
        if (runtime->point_captured) {
            float dx = point[0] - runtime->point.x;
            float dy = point[1] - runtime->point.y;
            float dz = point[2] - runtime->point.z;

            translate(D_00208E6C, &actor->transform.row[1], dy);
            translate(D_00208E6C, &actor->transform.row[2], dz);
            translate(D_00208E6C, &actor->transform.row[0], dx);
        } else {
            runtime->point_captured = 1;
        }
        runtime->point.x = point[0];
        runtime->point.y = point[1];
        runtime->point.z = point[2];
        runtime->anchor_x = D_00208E6C->position[0];
        runtime->anchor_z = D_00208E6C->position[2];
        runtime->position_bias = 0.09f;
    } else if (1.56666672f < time) {
        float blend;

        func_125E78(point, actor, D_002286F0);
        blend = (2.46666670f - time) / 0.9f;
        D_00208E6C->position[0] =
            (runtime->anchor_x - point[0]) * blend + point[0];
        D_00208E6C->position[2] =
            (runtime->anchor_z - point[2]) * blend + point[2];
        func_1240C0(&rotation, 2.0f);
        linked = D_00208E6C;
        func_124FC0(&linked->transform, &linked->transform, &rotation);
        translate(D_00208E6C, &actor->transform.row[1], runtime->position_bias);
        runtime->position_bias -= 0.00115386932f;
    }

    if (2.33333325f <= time && time < 2.46666670f) {
        float blend = (2.46666670f - time) / 0.133333445f;
        float scale;

        if (1.0f < blend) {
            blend = 1.0f;
        }
        if (blend < 0.0f) {
            blend = 0.0f;
        }
        scale = blend * 0.8f + 0.2f;
        scale_basis(&D_00208E6C->transform.row[0], scale);
        scale_basis(&D_00208E6C->transform.row[1], scale);
        scale_basis(&D_00208E6C->transform.row[2], scale);
    } else if (2.46666670f <= time) {
        D_00208E6C->flags |= 0x20u;
        func_0EF930(14, D_00208E6C->position);
    }
    runtime->previous_hook(actor);
}
