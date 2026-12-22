/* RAC5 role
 * Symbol: func_14F9F0
 * Name: SpawnParticlePair
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Creates two particles at the given point with the shared vector
 *   D_001CCD38. Both use the same width and height values and opposite spin
 *   values, but differ in size, kind and colour, and each takes its mode from
 *   a global, D_001BDAB4 or D_001BDAB8.
 * Evidence: Both calls go to func_0D4290, which looks up a batch by blend,
 *   mode and kind and then stores the point, the vector and the colour in a
 *   new record. The names of the size and spin parameters are inferred from
 *   how that callee stores them.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x14F9F0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x14F9F0 */
extern int D_001BDAB4;
extern int D_001BDAB8;
extern char D_001CCD38[];

extern void func_0D4290(int blend, void *pos, char *dir, float size, float f1, float width, float height,
                        float spin, float f5, unsigned int color, float f6, int kind, int mode, float f7,
                        int d, int e, int f, unsigned int tint);

static __inline__ void SpawnParticle(int blend, void *pos, float size, float f1, float width, float height,
                                     float spin, float f5, unsigned int color, float f6, int kind, int mode, float f7)
{
    func_0D4290(blend, pos, D_001CCD38, size, f1, width, height, spin, f5, color, f6, kind, mode, f7,
                1, 0, 0, 0xFFFFFFFF);
}

void func_14F9F0(void *pos)
{
    SpawnParticle(1, pos, 0.15f, 0.0f, 7.0001397f, 5.0000997f, 0.20000002f, 0.0f, 0xCC05E775, 0.0f, 3, D_001BDAB4, 0.0f);
    SpawnParticle(0, pos, 0.075f, 0.0f, 7.0001397f, 5.0000997f, -0.20000002f, 0.0f, 0xCC05E7CF, 0.0f, 1, D_001BDAB8, 0.0f);
}
