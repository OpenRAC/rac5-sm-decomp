/* RAC5 role
 * Symbol: func_162B90
 * Name: DrawSpriteTrail
 * Kind: descriptive
 * Subsystem: Effects / Sprites
 * Confidence: high
 * Behavior: Blends two packed colors by the given fraction, with the two
 *   colors swapped when the flag is clear, then draws thirty sprites along the
 *   direction from the start point. Sprite i has size 0.1 + 0.9 * i / 30 and
 *   lies three times its size along the direction. Each one is drawn in every
 *   enabled view.
 * Evidence: func_11F1C0 is the accepted packed color blend, and func_0990B0
 *   with func_09A548 is the sprite call pair that the accepted LEVEL_03_1E15D0
 *   uses with the same view mask D_0020EAF4. What object the trail belongs to
 *   is not known here.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x162B90; one complete USA placement
 */

/* LEVEL_03.REL:0x162B90 */
typedef struct RenderContext RenderContext;

extern unsigned int D_0021FCE4;
extern unsigned int D_0020EAF4;

extern unsigned int func_11F1C0(unsigned int a, unsigned int b, float t);
extern RenderContext *func_0990B0(unsigned int slot, int alternate);
extern void func_09A548(RenderContext *context, const float *position,
                        unsigned int effect_flags, float width, float height,
                        unsigned int color, int depth_offset);

static __inline__ void DrawSprite(const float *pos, unsigned int flags, float size, unsigned int color)
{
    unsigned int slot;
    unsigned int mask;

    for (slot = 0; slot < 1; slot++) {
        mask = 1 << slot;
        if (D_0020EAF4 & mask)
            func_09A548(func_0990B0(slot, 0), pos, flags, size, size, color, 0);
    }
}

void func_162B90(void *unused, float *dir, float *start, float blend, int reversed)
{
    float pos[3];
    float t;
    float first;
    float growth;
    float size;
    float distance;
    unsigned int color;
    unsigned int i;

    color = reversed ? func_11F1C0(0x3330FF50, 0x330000FF, blend) : func_11F1C0(0x330000FF, 0x3330FF50, blend);
    t = 0.0f;
    first = 0.1f;
    growth = 0.9f;
    for (i = 0; i < 30; i++) {
        size = growth * t + first;
        distance = size * 3.0f;
        pos[0] = start[0] + dir[0] * distance;
        pos[1] = start[1] + dir[1] * distance;
        pos[2] = start[2] + dir[2] * distance;
        DrawSprite(pos, D_0021FCE4, size, color);
        t += 0.03333334f;
    }
}
