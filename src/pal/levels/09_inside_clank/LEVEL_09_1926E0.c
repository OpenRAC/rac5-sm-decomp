/* RAC5 role
 * Symbol: func_1926E0
 * Name: SpawnHealthPickupSprites
 * Kind: descriptive
 * Subsystem: Effects / Sprites
 * Confidence: high
 * Behavior: Spawns four drifting sprites half a unit above the pickup. All fade from
 *   opaque to transparent with the same pink tint and a scaled step of 0.12.
 * Evidence: The PowerupHealth update and func_192650 both request this burst. The last
 *   func_0D84D8 call uses a smaller size and a different drift.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x193B80
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned int u32;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} RenderInput;

extern float D_00201A78[];
extern void func_0D84D8(int kind, const Vec3 *position, const float *basis, u32 color, u32 alternate_color, float f0, float f1, float f2, float f3, float f4, void *matrix, int mode, int tag);

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void func_1926E0(const RenderInput *input)
{
    Vec3 position;

    Copy(&position, &input->position);
    position.y = position.y + 0.5f;

    func_0D84D8(3, &position, D_00201A78, 0xffff8080u, 0x00ff8080u, 0.0f, 0.4f, 0.2f, -0.75f, (0.10000001f * STEP), 0, 3, 10);
    func_0D84D8(2, &position, D_00201A78, 0xffff8080u, 0x00ff8080u, 0.0f, 0.4f, 0.2f, -0.75f, (0.10000001f * STEP), 0, 1, 10);
    func_0D84D8(2, &position, D_00201A78, 0xffff8080u, 0x00ff8080u, 0.0f, 0.4f, 0.2f, -0.75f, (0.10000001f * STEP), 0, 1, 10);
    func_0D84D8(1, &position, D_00201A78, 0xffff8080u, 0x00ff8080u, 0.0f, 0.2f, 0.2f, -0.18f, (0.10000001f * STEP), 0, 1, 0x30);
}
