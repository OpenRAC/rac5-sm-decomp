/* RAC5 role
 * Symbol: func_158080
 * Name: UpdateAndDrawPulsingGlow
 * Kind: descriptive
 * Subsystem: Effects / Glow sprites
 * Confidence: high
 * Behavior: Advances a repeating four-phase pulse: the level rises to its
 *   peak, holds, falls to zero and pauses; after each pause the rise and fall
 *   speeds are multiplied by the rate factor and the hold and pause durations
 *   divided by it. While the level is above 0.01 it transforms a fixed local
 *   point by the object's matrix, records it with the color and level, and
 *   draws two sprites there, one at full size and one at half size, with alpha
 *   scaled by the level.
 * Evidence: func_116B28 is VEC_MulMat4Vec3 and func_090CD8 fills a position,
 *   flags, size and color record for each view enabled in D_001C9874, which is
 *   set to all ones first. The flag words D_001DAC9C and D_001DACA0 are set up
 *   by the HUD handle routine at 0x164A28; which object owns the pulse record
 *   is unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x158080; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x158080 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Mat4 Mat4;

typedef struct {
    Mat4 *mat_00;
    unsigned int color_04;
    float rise_08;
    float fall_0C;
    float level_10;
    float peak_14;
    float hold_18;
    float pause_1C;
    float rate_20;
    float timer_24;
    unsigned int state_28;
    float size_2C;
} Glow;

typedef union {
    unsigned int all;
    struct {
        unsigned int first : 1;
        unsigned int second : 1;
        unsigned int rest : 30;
    } view;
} ViewMask;

extern ViewMask D_001C9874;
extern unsigned int D_001DAC9C;
extern unsigned int D_001DACA0;
extern const Vec3 D_001F2160;

extern void func_116B28(Vec3 *dst, const Mat4 *mat, const Vec3 *v);
extern void func_082970(Vec3 *pos, unsigned int color, float size);
extern void func_090CD8(Vec3 *pos, unsigned int flags, int color, int b, float w, float h);

void func_158080(Glow *g)
{
    Vec3 pos;
    unsigned int color;
    float inv;

    switch (g->state_28) {
    case 0:
        g->level_10 = g->level_10 + g->rise_08;
        if (g->peak_14 <= g->level_10) {
            g->state_28 = 1;
            g->level_10 = g->peak_14;
            g->timer_24 = 0;
        }
        break;
    case 1:
        g->timer_24 = g->timer_24 + 1.0f;
        if (g->hold_18 <= g->timer_24) {
            g->timer_24 = 0;
            g->state_28 = 2;
        }
        break;
    case 2:
        g->level_10 = g->level_10 - g->fall_0C;
        if (g->level_10 <= 0.0f) {
            g->state_28 = 3;
            g->level_10 = 0.0f;
            g->timer_24 = 0;
        }
        break;
    case 3:
        g->timer_24 = g->timer_24 + 1.0f;
        if (g->pause_1C <= g->timer_24) {
            inv = 1.0f / g->rate_20;
            g->rise_08 = g->rise_08 * g->rate_20;
            g->fall_0C = g->fall_0C * g->rate_20;
            g->pause_1C = g->pause_1C * inv;
            g->hold_18 = g->hold_18 * inv;
            g->state_28 = 0;
            g->timer_24 = 0;
        }
        break;
    }
    if (0.01f < g->level_10) {
        func_116B28(&pos, g->mat_00, &D_001F2160);
        func_082970(&pos, g->color_04, g->level_10);
        color = (g->color_04 & 0xFFFFFF) | ((unsigned int)(int)((float)((g->color_04 >> 24) & 0xFF) * g->level_10 / g->peak_14) << 24);
        D_001C9874.all = 0xFFFFFFFF;
        func_090CD8(&pos, D_001DAC9C, color, 0, g->size_2C, g->size_2C);
        func_090CD8(&pos, D_001DACA0, color, 0, g->size_2C * 0.5f, g->size_2C * 0.5f);
    }
}
