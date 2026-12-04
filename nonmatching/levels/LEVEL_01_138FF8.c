/*
 * USA LEVEL_01.REL 0x138FF8 through 0x139280 (exclusive).
 * Pinned -O2 -G0 isolated link: 604 of 648 bytes by size,
 * 155 differing words, first differing word at +0x0.
 * Check the cache-hit versus first-initialization split and use the accepted
 * caller layout to align the prologue and first sqrtf call.
 */
/* Builds a frame and appends up to four entries to a cached actor state. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Row;

typedef struct {
    Row right, up, forward, position;
} Basis;

typedef struct {
    Vec3 axis;
    unsigned short flags;
} Orientation;

typedef struct {
    unsigned int entries[9];
    unsigned char used;
    unsigned char capacity;
    unsigned char created;
} State;

typedef struct {
    unsigned char unused[0x58];
    State *state;
} Actor;

extern Actor *D_00207104;
extern Vec3 D_00217E88;
extern Row D_00235140[4];
extern long long func_1392C0(void);
extern int func_024EA0(int, int);
extern void func_127A68(float *, float *, float *, float *);
extern unsigned int func_139E60(Basis *, int, int, unsigned char);
extern float sqrtf(float);

unsigned int func_138FF8(const Vec3 *position, Orientation *orientation, unsigned int **out)
{
    Basis basis;
    Vec3 direction;
    State *state;
    unsigned int count, i;
    int mark = 0;
    float squared;

    if (func_1392C0() == 0)
        return 0;

    direction.x = D_00235140[3].xyz.x - position->x;
    direction.y = D_00235140[3].xyz.y - position->y;
    direction.z = D_00235140[3].xyz.z - position->z;
    state = D_00207104->state;
    squared = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;
    if (squared >= 2.384185791015625e-7f) {
        float inv = 1.0f / sqrtf(squared);
        direction.x *= inv;
        direction.z *= inv;
        direction.y *= inv;
    }

    if (orientation->flags & 4) {
        func_127A68(&basis.right.xyz.x, &basis.forward.xyz.x, &orientation->axis.x, &direction.x);
        basis.up.xyz = orientation->axis;
    } else {
        func_127A68(&basis.right.xyz.x, &basis.forward.xyz.x, &D_00217E88.x, &direction.x);
        basis.up.xyz = D_00217E88;
    }
    basis.position.xyz = *position;
    basis.position.w = 1.0f;
    basis.right.w = 0.0f;
    basis.up.w = 0.0f;
    basis.forward.w = 0.0f;
    if (func_024EA0(5, -1) != 0)
        mark = state->created == 0;

    count = (unsigned int)state->capacity - state->used;
    if (count > 4)
        count = 4;
    *out = state->entries + state->used;
    for (i = 0; i < count; ++i) {
        unsigned int entry = func_139E60(&basis, (orientation->flags >> 2) & 1, mark, i);
        state->entries[state->used] = entry;
        ++state->used;
    }
    if (mark)
        state->created = count;
    return count;
}
