/* RAC5 role
 * Symbol: func_170C60
 * Name: EmitPickupBurst
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Places four groups of fading sprites half a unit above the object. All use
 *   a step near 0.12.
 * Evidence: The ring setup calls this burst. Four SpawnDriftingSprite calls share the
 *   color pair and the last uses a smaller size.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x171F88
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

extern float D_002317F8[];
extern void func_0E0AE8(int kind, const Vec3 *position, const float *basis, u32 color, u32 alternate_color, float f0, float f1, float f2, float f3, float f4, void *matrix, int mode, int tag);

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void func_170C60(const RenderInput *input)
{
    Vec3 position;

    Copy(&position, &input->position);
    position.y = position.y + 0.5f;

    func_0E0AE8(3, &position, D_002317F8, 0xffff8080u, 0x00ff8080u, 0.0f, 0.4f, 0.2f, -0.75f, (0.10000001f * STEP), 0, 3, 10);
    func_0E0AE8(2, &position, D_002317F8, 0xffff8080u, 0x00ff8080u, 0.0f, 0.4f, 0.2f, -0.75f, (0.10000001f * STEP), 0, 1, 10);
    func_0E0AE8(2, &position, D_002317F8, 0xffff8080u, 0x00ff8080u, 0.0f, 0.4f, 0.2f, -0.75f, (0.10000001f * STEP), 0, 1, 10);
    func_0E0AE8(1, &position, D_002317F8, 0xffff8080u, 0x00ff8080u, 0.0f, 0.2f, 0.2f, -0.15f, (0.10000001f * STEP), 0, 1, 0x30);
}
