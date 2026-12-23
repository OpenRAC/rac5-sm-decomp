/* RAC5 role
 * Symbol: func_076038
 * Name: InitDomeParticleGroups
 * Kind: inferred
 * Subsystem: Particles / Dome effect
 * Confidence: medium
 * Behavior: Creates the three particle groups of one effect when they do not
 *   exist yet and stores their numbers. Each group has a key with a texture
 *   and render bits, a draw and an update callback and a record size of 28 or
 *   68 bytes.
 * Evidence: func_096CB8 fills the key of a group and func_096E90 returns the
 *   number of a group. func_0764A0 draws strips along an axis, func_077BE8
 *   flat beams and func_076FE0 the rings of a dome. LEVEL_01:0x1B7DA8 calls it
 *   during its set-up. Which object owns the effect is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x076038; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x076038 */
extern int D_001FF0D4;
extern int D_001FF0D8;
extern int D_001FF0DC;
extern int D_002A11DC;
extern int D_002A127C;
extern int func_0764A0(void *vertices, int capacity, void *list, void *context);
extern void func_076448(void *group);
extern int func_077BE8(void *vertices, int capacity, void *list, void *context);
extern void func_077800(void *group);
extern int func_076FE0(void *vertices, int capacity, void *list, void *context);
extern void func_076F40(void *group);
extern void func_096CB8(char *buf, unsigned a, int (*f)(void *vertices, int capacity, void *list, void *context), int size, int b, int c, void (*g)(void *group));
extern int func_096E90(char *buf);
void func_076038(void)
{
    char buf[16];
    if (D_001FF0D4 < 0) {
        func_096CB8(buf, (D_002A11DC << 16) | 0xB0007059, func_0764A0, 0x1C, 0, -1, func_076448);
        D_001FF0D4 = func_096E90(buf);
    }
    if (D_001FF0D8 < 0) {
        func_096CB8(buf, (D_002A11DC << 16) | 0x98007059, func_077BE8, 0x44, 0, -1, func_077800);
        D_001FF0D8 = func_096E90(buf);
    }
    if (D_001FF0DC < 0) {
        func_096CB8(buf, (D_002A127C << 16) | 0x88007059, func_076FE0, 0x1C, 0, -1, func_076F40);
        D_001FF0DC = func_096E90(buf);
    }
}
