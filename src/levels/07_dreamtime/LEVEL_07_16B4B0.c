/* RAC5 role
 * Symbol: func_16B4B0
 * Name: SpawnSideEffectAndRetireChild
 * Kind: inferred
 * Subsystem: Dreamtime / Linked entity
 * Confidence: medium
 * Behavior: Computes a point 3.5 units along the owner direction, or 3.5
 *   units the other way when side is not zero, and passes it to func_0F0730
 *   and func_16BA80 together with the ignore entity of that side, which is
 *   dropped when owner flag 8 is set. It then compares the squared horizontal
 *   distance between the owner and the child linked for that side with
 *   D_003AAFE0 and calls func_1B7720 on the child when it is larger. Returns 1
 *   when an ignore entity was used.
 * Evidence: The owner supplies the direction at offset 0 and the position at
 *   0x30, and its link record holds two children followed by two ignore
 *   entities. func_1B7720 runs a helper over the four links of the child and
 *   then on the child itself. The effect selected by index 0 of func_0F0730 is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x16B4B0; one complete USA placement
 */

/* LEVEL_07.REL:0x16B4B0 */
typedef struct Entity Entity;

typedef struct {
    Entity *child[2];
    Entity *ignore[2];
} Links;

struct Entity {
    float forward[3];
    char pad0C[0x24];
    float pos[3];
    char pad3C[0x18];
    Links *links;
    char pad58[0xC];
    unsigned int flags;
};

extern float D_003AAFE0;
extern void func_0F0730(unsigned int index, float *pos);
extern void func_16BA80(Entity *owner, const float *position, int facing, const Entity *target);
extern void func_1B7720(Entity *entity);

static __inline__ void AddScaled(float *out, const float *base, const float *dir, float scale)
{
    float x = dir[0] * scale;
    float y = dir[1] * scale;
    float z = dir[2] * scale;

    out[0] = base[0] + x;
    out[1] = base[1] + y;
    out[2] = base[2] + z;
}

static __inline__ float DistXZ2(const float *a, const float *b)
{
    float dx = a[0] - b[0];
    float dz = a[2] - b[2];

    return dx * dx + dz * dz;
}

int func_16B4B0(Entity *owner, unsigned char side)
{
    Links *links = owner->links;
    float scale = side != 0 ? -3.5f : 3.5f;
    Entity *ignore = links->ignore[side];
    float point[3];
    Entity *child;

    if (owner->flags & 8)
        ignore = 0;
    AddScaled(point, owner->pos, owner->forward, scale);
    func_0F0730(0, point);
    func_16BA80(owner, point, 1, ignore);
    child = links->child[side];
    if (D_003AAFE0 < DistXZ2(child->pos, owner->pos))
        func_1B7720(child);
    return ignore != 0;
}
