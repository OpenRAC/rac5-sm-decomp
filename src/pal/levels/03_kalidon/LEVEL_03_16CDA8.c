/* RAC5 role
 * Symbol: func_16CDA8
 * Name: DrawGlowTrail
 * Kind: descriptive
 * Subsystem: Effects / Sprites
 * Confidence: high
 * Behavior: Draws five pairs of sprites at points that start at the given
 *   position and step backwards along the given direction by 0.2 of its length
 *   each time. Each pair is a larger sprite and a smaller one with fixed
 *   sizes, colors and opposite offsets.
 * Evidence: func_0E4A30 receives the point, the shared data D_00230D78, a
 *   packed color and fixed size settings for each sprite; no state is changed.
 *   The meaning of the layer, count and style values is unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x16E100
 */

/* LEVEL_03.REL:0x16E100 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

extern char D_00230D78[];

extern void func_0E4A30(int layer, Vec4 *position, void *texture,
                        float size, float f13, float width, float height, float offset, float f17,
                        unsigned int color, float f18, int count, int style, float f19,
                        int t2, int t3, int stack_0, unsigned int stack_8);

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Translate(Vec4 *v, float x, float y, float z)
{
    v->x += x;
    v->y += y;
    v->z += z;
}

static __inline__ void DrawGlow(Vec4 *position)
{
    func_0E4A30(1, position, D_00230D78,
                0.1875f, 0.0f, 2.9167247f, (2.5000498f / STEP), (0.20000002f * STEP), 0.0f,
                0xCC05E775u, 0.0f, 3, 9, 0.0f, 1, 1, 0, 0xFFFFFFFFu);
    func_0E4A30(0, position, D_00230D78,
                0.112500004f, 0.0f, 2.9167247f, (2.5000498f / STEP), -(0.20000002f * STEP), 0.0f,
                0xCC05E7CFu, 0.0f, 1, 9, 0.0f, 1, 1, 0, 0xFFFFFFFFu);
}

void func_16CDA8(const Vec4 *start, const Vec4 *direction)
{
    Vec4 position;
    unsigned int i;
    float distance;

    for (i = 0; i < 5; i++) {
        Copy(&position, start);
        distance = i * -0.2f;
        Translate(&position, direction->x * distance, direction->y * distance, direction->z * distance);
        DrawGlow(&position);
    }
}
