/* USA LEVEL_01.REL:0x03EEE0, 244-byte body.
 * gnu-ee-trial-divpad / gnu-ee-trial links 252 bytes.
 * 14 differing words, first at +0xC4.
 * The typed layout preserves the complete body up to the square root.
 * Reopen with a qualified divide-only spacing route and a control for the
 * sqrtf fallback.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3c[0x234];
    float horizontal_distance;
    char pad274[4];
    Vec3 previous_pos;
    char pad284[4];
    Vec3 difference;
    char pad294[4];
    Vec3 scaled_difference;
} Body;

extern float D_00231930[1];
extern float sqrtf(float);

static __inline__ void Sub3(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy3(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale3(Vec3 *out, Vec3 *in, float inv)
{
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

void func_03EEE0(Body *body)
{
    Vec3 delta;

    Sub3(&delta, &body->position, &body->previous_pos);
    Copy3(&body->difference, &delta);
    if (D_00231930[0] > 0.0f)
        Scale3(&body->scaled_difference, &delta, 1.0f / D_00231930[0]);
    body->horizontal_distance = sqrtf(delta.x * delta.x + delta.z * delta.z);
}
