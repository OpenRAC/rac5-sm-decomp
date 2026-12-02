/*
 * USA LEVEL_01.REL candidate [0x0549D8, 0x054AF8).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 276 / 288 bytes.
 * First differing word at +0x4.
 * Recover the concrete vector aggregate and argument aliases around the
 * magnitude and setup calls, then compare the floating-point temporary
 * lifetimes.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct {
    char pad0[0x30];
    Vec3 pos;
    float w;
    char pad1[0x1B4 - 0x40];
    Vec3 vel;
    int i1C0;
    char pad2[0xC5C - 0x1C4];
    Vec3 acc;
} Ctx;

extern float func_07CA90(void *);
extern void func_0550E0(Ctx *, Vec3 *);
extern void func_054E98(Ctx *, Vec3 *, float);

void func_0549D8(Ctx *ctx, float threshold, float duration)
{
    char *state = (char *)ctx;
    float elapsed = func_07CA90(*(void **)(state + 0x59c));
    Vec3 *normal = (Vec3 *)(state + 0x2f4);
    const Vec3 *motion = (const Vec3 *)(state + 0x974);
    Vec3 *tangent = (Vec3 *)(state + 0x210);
    Vec3 projected;
    float dot = motion->x * normal->x + motion->y * normal->y +
                motion->z * normal->z;

    projected.x = dot * normal->x;
    tangent->x = motion->x - projected.x;
    projected.y = dot * normal->y;
    tangent->y = motion->y - projected.y;
    projected.z = dot * normal->z;
    tangent->z = motion->z - projected.z;
    *(float *)(state + 0x26c) = 1.0f;
    *(float *)(state + 0x240) = elapsed < threshold ? duration : 0.0f;
    func_0550E0(ctx, normal);
    projected.x = -*(float *)(state + 0x200);
    projected.y = -*(float *)(state + 0x204);
    projected.z = -*(float *)(state + 0x208);
    func_054E98(ctx, &projected, *(float *)(state + 0x23c));
}
