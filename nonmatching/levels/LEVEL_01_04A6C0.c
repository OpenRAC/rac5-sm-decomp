/* USA LEVEL_01:0x04A6C0. Probe the wall twice and save the contact. */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Vec4;

typedef struct {
    Vec3 normal;
    unsigned short flags;
    unsigned short result[5];
} WallHit;

typedef struct {
    char pad00[0x24];
    int mode;
} ControlState;

typedef struct {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec4 position;
    char pad40[0x98];
    unsigned int inputs;
    char padDC[0x26];
    short next_state;
    char pad104[0x70];
    Vec3 wall_normal;
    char pad180[4];
    Vec3 contact;
    char pad190[4];
    Vec4 start;
    char pad1A4[0x5C];
    Vec3 probe_dir;
    char pad20C[0x754];
    unsigned long long flags;
} WallActor;

extern ControlState *D_001F3FAC;
extern int func_020CE0(float limit, float *distance, WallHit *hit,
                       const Vec3 *start, const Vec3 *direction, int mask, int flags, int extra);

int func_04A6C0(WallActor *actor)
{
    const float offset = 0.75f;
    WallHit hit;
    Vec3 start;
    Vec3 direction;
    float distance;
    int result;

    if (!(actor->flags & (1ULL << 45)))
        return 0;
    if (D_001F3FAC->mode == 2) {
        if (!(actor->inputs & 0x4100))
            return 0;
    } else if (!(actor->inputs & 0x4000)) {
        return 0;
    }

    start.x = actor->position.xyz.x;
    start.y = actor->position.xyz.y + offset;
    start.z = actor->position.xyz.z;
    direction = actor->probe_dir;
    if (!func_020CE0(offset, &distance, &hit, &start, &direction, 0x838, 0, 0))
        return 0;
    if (hit.flags & 1)
        return 0;
    if (hit.flags & 0x80)
        return 0;
    if (0.03f < __builtin_fabsf(hit.normal.y))
        return 0;

    actor->wall_normal.x = hit.normal.x;
    actor->wall_normal.y = hit.normal.y;
    actor->wall_normal.z = hit.normal.z;
    if (-0.866f < actor->wall_normal.x * actor->forward.x +
                  actor->wall_normal.z * actor->forward.z)
        return 0;

    start.y -= offset;
    result = func_020CE0(offset, &distance, &hit, &start, &direction, 0x838, 0, 0);
    if (!result)
        return 0;
    if (0.001f < __builtin_fabsf(hit.normal.x - actor->wall_normal.x))
        return 0;
    /* These exits preserve the second probe's result before any contact write. */
    if (0.001f < __builtin_fabsf(hit.normal.y - actor->wall_normal.y))
        return result;
    if (0.001f < __builtin_fabsf(hit.normal.z - actor->wall_normal.z))
        return result;

    actor->contact.x = distance * direction.x;
    actor->contact.y = distance * direction.y;
    actor->contact.z = distance * direction.z;
    actor->contact.x += start.x;
    actor->contact.y += start.y;
    actor->contact.z += start.z;
    actor->start.xyz.x = actor->position.xyz.x;
    actor->start.xyz.y = actor->position.xyz.y;
    actor->start.xyz.z = actor->position.xyz.z;
    actor->start.w = actor->position.w;
    actor->next_state = 0x3A;
    return 1;
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 636 of 724 retail bytes.
 * First differing word at +0x10 (GPR/FPR save order).
 * Recover the query workspace and the lifetime of the two surface-normal comparisons.
 */
