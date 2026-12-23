/* RAC5 role
 * Symbol: func_075788
 * Name: InitDomeParticleGroups
 * Kind: inferred
 * Subsystem: Particles / Dome effect
 * Confidence: medium
 * Behavior: Creates the three particle groups of one effect when they do not
 *   exist yet and stores their numbers. Each group has a key with a texture
 *   and render bits, a draw and an update callback and a record size of 28 or
 *   68 bytes.
 * Evidence: func_096578 fills the key of a group and func_096750 returns the
 *   number of a group. func_075BF0 draws strips along an axis, func_077338
 *   flat beams and func_076730 the rings of a dome. LEVEL_01:0x1B7DA8 calls it
 *   during its set-up. Which object owns the effect is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x075788; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x075788 */
extern int D_0020E754;
extern int D_0020E758;
extern int D_0020E75C;
extern int D_002B2C5C;
extern int D_002B2CFC;
extern int func_075BF0(void *vertices, int capacity, void *list, void *context);
extern void func_075B98(void *group);
extern int func_077338(void *vertices, int capacity, void *list, void *context);
extern void func_076F50(void *group);
extern int func_076730(void *vertices, int capacity, void *list, void *context);
extern void func_076690(void *group);
extern void func_096578(char *buf, unsigned a, int (*f)(void *vertices, int capacity, void *list, void *context), int size, int b, int c, void (*g)(void *group));
extern int func_096750(char *buf);
void func_075788(void)
{
    char buf[16];
    if (D_0020E754 < 0) {
        func_096578(buf, (D_002B2C5C << 16) | 0xB0007059, func_075BF0, 0x1C, 0, -1, func_075B98);
        D_0020E754 = func_096750(buf);
    }
    if (D_0020E758 < 0) {
        func_096578(buf, (D_002B2C5C << 16) | 0x98007059, func_077338, 0x44, 0, -1, func_076F50);
        D_0020E758 = func_096750(buf);
    }
    if (D_0020E75C < 0) {
        func_096578(buf, (D_002B2CFC << 16) | 0x88007059, func_076730, 0x1C, 0, -1, func_076690);
        D_0020E75C = func_096750(buf);
    }
}
