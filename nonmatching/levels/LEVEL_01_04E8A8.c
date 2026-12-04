/* USA LEVEL_01:0x04E8A8. Measure an aligned turn and set its timer. */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Vec4;

typedef struct {
    char pad00[0xC0];
    Vec4 heading;
    float speed;
    char padD4[0x12C];
    Vec3 axis;
    char pad20C[0x344];
    unsigned int timer;
} TurnActor;

extern Vec3 D_00217E88;
extern unsigned int D_001F4790;
extern unsigned int func_1EB278(float value);
extern float func_123A08(const Vec3 *a, const Vec3 *b, int mode);
extern float sqrtf(float x);

float func_04E8A8(TurnActor *actor)
{
    Vec4 heading;
    Vec3 perpendicular;
    Vec3 *axis = &actor->axis;
    float length_sq;
    float angle;

    if (actor->timer != 0 && --actor->timer == 0)
        actor->timer = 0;

    heading = actor->heading;
    if (actor->speed < 0.1f)
        return 0.0f;

    perpendicular.x = axis->y * D_00217E88.z - axis->z * D_00217E88.y;
    perpendicular.y = axis->z * D_00217E88.x - axis->x * D_00217E88.z;
    perpendicular.z = axis->x * D_00217E88.y - axis->y * D_00217E88.x;
    length_sq = perpendicular.x * perpendicular.x + perpendicular.y * perpendicular.y +
                perpendicular.z * perpendicular.z;
    if (!(length_sq < 2.384185791015625e-7f)) {
        float inv = 1.0f / sqrtf(length_sq);
        perpendicular.x *= inv;
        perpendicular.y *= inv;
        perpendicular.z *= inv;
    }
    angle = func_123A08(&heading.xyz, &perpendicular, 1);
    if (axis->x * heading.xyz.x + axis->y * heading.xyz.y + axis->z * heading.xyz.z < 0.0f)
        angle = -angle;
    if (angle < 0.0872664675116539f || 2.356194496154785f < angle)
        return 0.0f;

    actor->timer = func_1EB278((float)D_001F4790 * 0.0166669990867376f * 60.0f);
    return angle;
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 596 of 620 retail bytes.
 * First differing word at +0x10 (GPR/FPR save order).
 * Check the call-live heading aggregate and floating-point divide schedule against accepted turn/vector routines.
 */
