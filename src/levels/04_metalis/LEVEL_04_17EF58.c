/* RAC5 role
 * Symbol: func_17EF58
 * Name: SpawnParticlePair
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Creates two particles at the given point with the shared vector
 *   D_002317F8. Both use the same width and height values and opposite spin
 *   values, but differ in size, kind and colour, and each takes its mode from
 *   a global, D_002210AC or D_002210B0.
 * Evidence: Both calls go to func_0EA508, which looks up a batch by blend,
 *   mode and kind and then stores the point, the vector and the colour in a
 *   new record. The names of the size and spin parameters are inferred from
 *   how that callee stores them.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17EF58; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x17EF58 */
extern int D_002210AC;
extern int D_002210B0;
extern char D_002317F8[];

extern void func_0EA508(int blend, void *pos, char *dir, float size, float f1, float width, float height,
                        float spin, float f5, unsigned int color, float f6, int kind, int mode, float f7,
                        int d, int e, int f, unsigned int tint);

static __inline__ void SpawnParticle(int blend, void *pos, float size, float f1, float width, float height,
                                     float spin, float f5, unsigned int color, float f6, int kind, int mode, float f7)
{
    func_0EA508(blend, pos, D_002317F8, size, f1, width, height, spin, f5, color, f6, kind, mode, f7,
                1, 0, 0, 0xFFFFFFFF);
}

void func_17EF58(void *pos)
{
    SpawnParticle(1, pos, 0.15f, 0.0f, 7.0001397f, 5.0000997f, 0.20000002f, 0.0f, 0xCC05E775, 0.0f, 3, D_002210AC, 0.0f);
    SpawnParticle(0, pos, 0.075f, 0.0f, 7.0001397f, 5.0000997f, -0.20000002f, 0.0f, 0xCC05E7CF, 0.0f, 1, D_002210B0, 0.0f);
}
