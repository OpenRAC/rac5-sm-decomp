/* USA LEVEL_07.REL 0x1B71F0, 340-byte candidate.
 * pinned/gnu-ee-trial at -O2 -G0 linked 316 bytes with
 * 84 differing words, first at +0x4.
 * Test measuring the producer's vector layout and retaining separate basis pointers across the four-child loop.
 */
typedef struct {
    float x, y, z;
    float pad;
} Vec4;

typedef struct Entity Entity;
struct Entity {
    Vec4 basis[3];
    Vec4 pos;
    char pad40[0x14];
    Entity **children;
};

typedef struct {
    float forward;
    float side;
} Offset;

extern Offset D_0023C820[4];

void func_1B71F0(Entity *owner, void *buffer)
{
    const Vec4 *basis = buffer;
    Entity **children = owner->children;
    unsigned int i;

    for (i = 0; i < 4; ++i) {
        Entity *child = children[i];
        if (child != 0) {
            Vec4 *pos = &child->pos;
            float side = D_0023C820[i].side;
            float forward = D_0023C820[i].forward;

            child->pos.y = owner->pos.y;
            child->pos.x = basis[3].x + owner->basis[2].x * side;
            pos->z = basis[3].z + owner->basis[2].z * side;
            child->pos.x += owner->basis[0].x * forward;
            pos->z += owner->basis[0].z * forward;

            if (i == 0 || i == 2) {
                child->basis[2].x = basis[1].x;
                child->basis[2].y = basis[1].y;
                child->basis[2].z = basis[1].z;
                child->basis[0].x = -basis[0].x;
                child->basis[0].y = -basis[0].y;
                child->basis[0].z = -basis[0].z;
            } else {
                child->basis[2].x = -basis[1].x;
                child->basis[2].y = -basis[1].y;
                child->basis[2].z = -basis[1].z;
                child->basis[0].x = basis[0].x;
                child->basis[0].y = basis[0].y;
                child->basis[0].z = basis[0].z;
            }
            child->basis[1].x = basis[2].x;
            child->basis[1].y = basis[2].y;
            child->basis[1].z = basis[2].z;
        }
    }
}
