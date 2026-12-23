/* RAC5 role
 * Symbol: func_066918
 * Name: InitDomeParticleGroups
 * Kind: inferred
 * Subsystem: Particles / Dome effect
 * Confidence: medium
 * Behavior: Creates the three particle groups of one effect when they do not
 *   exist yet and stores their numbers. Each group has a key with a texture
 *   and render bits, a draw and an update callback and a record size of 28 or
 *   68 bytes.
 * Evidence: func_087530 fills the key of a group and func_087708 returns the
 *   number of a group. func_066D80 draws strips along an axis, func_0684C8
 *   flat beams and func_0678C0 the rings of a dome. LEVEL_01:0x1B7DA8 calls it
 *   during its set-up. Which object owns the effect is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x066918; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x066918 */
extern int D_001A3B24;
extern int D_001A3B28;
extern int D_001A3B2C;
extern int D_0024E25C;
extern int D_0024E2FC;
extern int func_066D80(void *vertices, int capacity, void *list, void *context);
extern void func_066D28(void *group);
extern int func_0684C8(void *vertices, int capacity, void *list, void *context);
extern void func_0680E0(void *group);
extern int func_0678C0(void *vertices, int capacity, void *list, void *context);
extern void func_067820(void *group);
extern void func_087530(char *buf, unsigned a, int (*f)(void *vertices, int capacity, void *list, void *context), int size, int b, int c, void (*g)(void *group));
extern int func_087708(char *buf);
void func_066918(void)
{
    char buf[16];
    if (D_001A3B24 < 0) {
        func_087530(buf, (D_0024E25C << 16) | 0xB0007059, func_066D80, 0x1C, 0, -1, func_066D28);
        D_001A3B24 = func_087708(buf);
    }
    if (D_001A3B28 < 0) {
        func_087530(buf, (D_0024E25C << 16) | 0x98007059, func_0684C8, 0x44, 0, -1, func_0680E0);
        D_001A3B28 = func_087708(buf);
    }
    if (D_001A3B2C < 0) {
        func_087530(buf, (D_0024E2FC << 16) | 0x88007059, func_0678C0, 0x1C, 0, -1, func_067820);
        D_001A3B2C = func_087708(buf);
    }
}
