/* USA LEVEL_08.REL at 1AF750, measured 2 December 2026.
 * The GNU EE divpad route links 924 of 960 bytes with 231 differing words
 * starting at +0x00. The named calls are displaced with the changed schedule.
 * Revisit after recovering the original square-root lowering and the lifetime
 * of the shared position and render state across the two billboard draws.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 right;
    float axis_w;
    char pad10[0x20];
    Vec3 position;
} Transform;

typedef struct RenderContext RenderContext;

extern unsigned int D_002E7040[];
extern unsigned int D_0023F334;
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern unsigned int func_132158(unsigned int from, unsigned int to, float weight);
extern int func_0A13C8(int index, int alternate);
extern void func_0A3548(RenderContext *context, const Vec3 *position, unsigned int texture,
                        unsigned int color, int depth, float width, float height,
                        float rotation_x, float rotation_y);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ void DrawBillboard(const Vec3 *position, float min_size, float size_range,
                                     unsigned int from, unsigned int to)
{
    unsigned int texture = (D_002E7040[64] << 16) | 0x80007045u;
    float size = RandomUnit() * size_range + min_size;
    unsigned int color = func_132158(from, to, RandomUnit());
    float angle = RandomUnit() * 6.2831855f - 3.1415927f;
    float rotation_x = cosf(angle);
    float rotation_y = sqrtf(1.0f - rotation_x * rotation_x);
    unsigned int index;

    if (angle < 0.0f)
        rotation_y = -rotation_y;

    for (index = 0; index < 1; ++index) {
        if (D_0023F334 & (1u << index)) {
            RenderContext *context = (RenderContext *)func_0A13C8(index, 0);

            func_0A3548(context, position, texture, color, 400, size, size, rotation_x, rotation_y);
        }
    }
}

void func_1AF750(const Transform *transform)
{
    Vec3 position;

    position.x = transform->position.x + transform->right.x * 0.3f;
    position.y = transform->position.y + transform->right.y * 0.3f;
    position.z = transform->position.z + transform->right.z * 0.3f;
    DrawBillboard(&position, 0.4f, 0.20000001788139343f, 0xFF0099FFu, 0xFF0050B0u);
    DrawBillboard(&position, 0.2f, 0.3f, 0xFF90F6FFu, 0xFF30A6AFu);
}
