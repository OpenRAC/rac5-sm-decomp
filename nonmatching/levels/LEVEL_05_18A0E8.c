/* USA LEVEL_05 0x18A0E8, pinned / gnu-ee-trial, -O2 -G0.
 * 316/332 linked bytes. The initial frame differs at +0x08.
 * Recover the source of the color accumulator before retrying the vector schedule. */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis_x;
    char pad0c[0x14];
    Vec3 axis_z;
    char pad2c[4];
    Vec3 position;
} Emitter;

typedef struct {
    float x, z;
} Offset;

extern const Offset D_00211318[10];
extern unsigned int D_001F7804;
extern int func_1DA670(float value);
extern void func_0989B0(Vec3 *pos, unsigned int key, int color, int life,
                       float first, float second);

static inline void add_scaled(Vec3 *out, const Vec3 *base, const Vec3 *axis, float scale)
{
    out->x = base->x + axis->x * scale;
    out->y = base->y + axis->y * scale;
    out->z = base->z + axis->z * scale;
}

void func_18A0E8(Emitter *emitter, float intensity)
{
    Vec3 pos;
    unsigned int i;
    unsigned int color = ((unsigned int)func_1DA670(68.0f * intensity) << 24) | 0x0033FF33U;

    for (i = 0; i < 10; ++i) {
        add_scaled(&pos, &emitter->position, &emitter->axis_x, D_00211318[i].x);
        add_scaled(&pos, &pos, &emitter->axis_z, D_00211318[i].z);
        func_0989B0(&pos, D_001F7804, color, 100, 1.0f, 1.0f);
    }
}
