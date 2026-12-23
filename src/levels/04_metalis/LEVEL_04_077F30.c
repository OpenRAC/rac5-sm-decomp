/* RAC5 role
 * Symbol: func_077F30
 * Name: InitDomeParticleGroups
 * Kind: inferred
 * Subsystem: Particles / Dome effect
 * Confidence: medium
 * Behavior: Creates the three particle groups of one effect when they do not
 *   exist yet and stores their numbers. Each group has a key with a texture
 *   and render bits, a draw and an update callback and a record size of 28 or
 *   68 bytes.
 * Evidence: func_099A40 fills the key of a group and func_099C18 returns the
 *   number of a group. func_078438 draws strips along an axis, func_079B80
 *   flat beams and func_078F78 the rings of a dome. LEVEL_01:0x1B7DA8 calls it
 *   during its set-up. Which object owns the effect is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x077F30; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x077F30 */
extern int D_0020F594;
extern int D_0020F598;
extern int D_0020F59C;
extern int D_002B25DC;
extern int D_002B267C;
extern int func_078438(void *vertices, int capacity, void *list, void *context);
extern void func_0783E0(void *group);
extern int func_079B80(void *vertices, int capacity, void *list, void *context);
extern void func_079798(void *group);
extern int func_078F78(void *vertices, int capacity, void *list, void *context);
extern void func_078ED8(void *group);
extern void func_099A40(char *buf, unsigned a, int (*f)(void *vertices, int capacity, void *list, void *context), int size, int b, int c, void (*g)(void *group));
extern int func_099C18(char *buf);
void func_077F30(void)
{
    char buf[16];
    if (D_0020F594 < 0) {
        func_099A40(buf, (D_002B25DC << 16) | 0xB0007059, func_078438, 0x1C, 0, -1, func_0783E0);
        D_0020F594 = func_099C18(buf);
    }
    if (D_0020F598 < 0) {
        func_099A40(buf, (D_002B25DC << 16) | 0x98007059, func_079B80, 0x44, 0, -1, func_079798);
        D_0020F598 = func_099C18(buf);
    }
    if (D_0020F59C < 0) {
        func_099A40(buf, (D_002B267C << 16) | 0x88007059, func_078F78, 0x1C, 0, -1, func_078ED8);
        D_0020F59C = func_099C18(buf);
    }
}
