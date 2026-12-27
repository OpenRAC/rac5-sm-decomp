/* RAC5 role
 * Symbol: func_16F190
 * Name: SpawnParticlePair
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Creates two particles at the given point with the shared vector
 *   D_00220DF8. Both use the same width and height values and opposite spin
 *   values, but differ in size, kind and colour, and each takes its mode from
 *   a global, D_002104EC or D_002104F0.
 * Evidence: Both calls go to func_0E6088, which looks up a batch by blend,
 *   mode and kind and then stores the point, the vector and the colour in a
 *   new record. The names of the size and spin parameters are inferred from
 *   how that callee stores them.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1704D8
 */

/* LEVEL_10.REL:0x1704D8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int D_002104EC;
extern int D_002104F0;
extern char D_00220DF8[];

extern void func_0E6088(int blend, void *pos, char *dir, float size, float f1, float width, float height,
                        float spin, float f5, unsigned int color, float f6, int kind, int mode, float f7,
                        int d, int e, int f, unsigned int tint);

static __inline__ void SpawnParticle(int blend, void *pos, float size, float f1, float width, float height,
                                     float spin, float f5, unsigned int color, float f6, int kind, int mode, float f7)
{
    func_0E6088(blend, pos, D_00220DF8, size, f1, width, height, spin, f5, color, f6, kind, mode, f7,
                1, 0, 0, 0xFFFFFFFF);
}

void func_16F190(void *pos)
{
    SpawnParticle(1, pos, 0.15f, 0.0f, 5.8334494f, (5.0000997f / STEP), (0.20000002f * STEP), 0.0f, 0xCC05E775, 0.0f, 3, D_002104EC, 0.0f);
    SpawnParticle(0, pos, 0.075f, 0.0f, 5.8334494f, (5.0000997f / STEP), -(0.20000002f * STEP), 0.0f, 0xCC05E7CF, 0.0f, 1, D_002104F0, 0.0f);
}
