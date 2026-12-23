/* RAC5 role
 * Symbol: func_075998
 * Name: InitDomeParticleGroups
 * Kind: inferred
 * Subsystem: Particles / Dome effect
 * Confidence: medium
 * Behavior: Creates the three particle groups of one effect when they do not
 *   exist yet and stores their numbers. Each group has a key with a texture
 *   and render bits, a draw and an update callback and a record size of 28 or
 *   68 bytes.
 * Evidence: func_096948 fills the key of a group and func_096B20 returns the
 *   number of a group. func_075E00 draws strips along an axis, func_077548
 *   flat beams and func_076940 the rings of a dome. LEVEL_01:0x1B7DA8 calls it
 *   during its set-up. Which object owns the effect is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x075998; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x075998 */
extern int D_001F60D4;
extern int D_001F60D8;
extern int D_001F60DC;
extern int D_00297DDC;
extern int D_00297E7C;
extern int func_075E00(void *vertices, int capacity, void *list, void *context);
extern void func_075DA8(void *group);
extern int func_077548(void *vertices, int capacity, void *list, void *context);
extern void func_077160(void *group);
extern int func_076940(void *vertices, int capacity, void *list, void *context);
extern void func_0768A0(void *group);
extern void func_096948(char *buf, unsigned a, int (*f)(void *vertices, int capacity, void *list, void *context), int size, int b, int c, void (*g)(void *group));
extern int func_096B20(char *buf);
void func_075998(void)
{
    char buf[16];
    if (D_001F60D4 < 0) {
        func_096948(buf, (D_00297DDC << 16) | 0xB0007059, func_075E00, 0x1C, 0, -1, func_075DA8);
        D_001F60D4 = func_096B20(buf);
    }
    if (D_001F60D8 < 0) {
        func_096948(buf, (D_00297DDC << 16) | 0x98007059, func_077548, 0x44, 0, -1, func_077160);
        D_001F60D8 = func_096B20(buf);
    }
    if (D_001F60DC < 0) {
        func_096948(buf, (D_00297E7C << 16) | 0x88007059, func_076940, 0x1C, 0, -1, func_0768A0);
        D_001F60DC = func_096B20(buf);
    }
}
