/* USA LEVEL_07.REL 0x16B4B0, 292-byte candidate.
 * pinned/gnu-ee-trial at -O2 -G0 linked 292 bytes with
 * 24 differing words, first at +0x3C.
 * Recover the float geometry helper form that stores X before loading the remaining position components.
 */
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
extern void func_16BA80(Entity *owner, float *pos, int mode, Entity *ignore);
extern void func_1B7720(Entity *entity);

int func_16B4B0(Entity *owner, unsigned char side)
{
    Links *links = owner->links;
    float scale = side != 0 ? -3.5f : 3.5f;
    Entity *ignore = links->ignore[side];
    float *pos = owner->pos;
    float point[3];
    Entity *child;
    float dx, dz;

    point[0] = owner->pos[0] + owner->forward[0] * scale;
    if (owner->flags & 8)
        ignore = 0;
    point[1] = pos[1] + owner->forward[1] * scale;
    point[2] = pos[2] + owner->forward[2] * scale;
    func_0F0730(0, point);
    func_16BA80(owner, point, 1, ignore);
    child = links->child[side];
    dx = child->pos[0] - owner->pos[0];
    dz = child->pos[2] - pos[2];
    if (D_003AAFE0 < dx * dx + dz * dz)
        func_1B7720(child);
    return ignore != 0;
}
