/* RAC5 role
 * Symbol: func_06F990
 * Name: InitDomeParticleGroups
 * Kind: inferred
 * Subsystem: Particles / Dome effect
 * Confidence: medium
 * Behavior: Creates the three particle groups of one effect when they do not
 *   exist yet and stores their numbers. Each group has a key with a texture
 *   and render bits, a draw and an update callback and a record size of 28 or
 *   68 bytes.
 * Evidence: func_08F748 fills the key of a group and func_08F920 returns the
 *   number of a group. func_06FE98 draws strips along an axis, func_0715E0
 *   flat beams and func_0709D8 the rings of a dome. LEVEL_01:0x1B7DA8 calls it
 *   during its set-up. Which object owns the effect is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x06F990; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x06F990 */
extern int D_001C6D54;
extern int D_001C6D58;
extern int D_001C6D5C;
extern int D_00263C9C;
extern int D_00263D3C;
extern int func_06FE98(void *vertices, int capacity, void *list, void *context);
extern void func_06FE40(void *group);
extern int func_0715E0(void *vertices, int capacity, void *list, void *context);
extern void func_0711F8(void *group);
extern int func_0709D8(void *vertices, int capacity, void *list, void *context);
extern void func_070938(void *group);
extern void func_08F748(char *buf, unsigned a, int (*f)(void *vertices, int capacity, void *list, void *context), int size, int b, int c, void (*g)(void *group));
extern int func_08F920(char *buf);
void func_06F990(void)
{
    char buf[16];
    if (D_001C6D54 < 0) {
        func_08F748(buf, (D_00263C9C << 16) | 0xB0007059, func_06FE98, 0x1C, 0, -1, func_06FE40);
        D_001C6D54 = func_08F920(buf);
    }
    if (D_001C6D58 < 0) {
        func_08F748(buf, (D_00263C9C << 16) | 0x98007059, func_0715E0, 0x44, 0, -1, func_0711F8);
        D_001C6D58 = func_08F920(buf);
    }
    if (D_001C6D5C < 0) {
        func_08F748(buf, (D_00263D3C << 16) | 0x88007059, func_0709D8, 0x1C, 0, -1, func_070938);
        D_001C6D5C = func_08F920(buf);
    }
}
