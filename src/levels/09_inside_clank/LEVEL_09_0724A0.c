/* RAC5 role
 * Symbol: func_0724A0
 * Name: InitDomeParticleGroups
 * Kind: inferred
 * Subsystem: Particles / Dome effect
 * Confidence: medium
 * Behavior: Creates the three particle groups of one effect when they do not
 *   exist yet and stores their numbers. Each group has a key with a texture
 *   and render bits, a draw and an update callback and a record size of 28 or
 *   68 bytes.
 * Evidence: func_0930A0 fills the key of a group and func_093278 returns the
 *   number of a group. func_072908 draws strips along an axis, func_074050
 *   flat beams and func_073448 the rings of a dome. LEVEL_01:0x1B7DA8 calls it
 *   during its set-up. Which object owns the effect is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0724A0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0724A0 */
extern int D_001DFED4;
extern int D_001DFED8;
extern int D_001DFEDC;
extern int D_0027F55C;
extern int D_0027F5FC;
extern int func_072908(void *vertices, int capacity, void *list, void *context);
extern void func_0728B0(void *group);
extern int func_074050(void *vertices, int capacity, void *list, void *context);
extern void func_073C68(void *group);
extern int func_073448(void *vertices, int capacity, void *list, void *context);
extern void func_0733A8(void *group);
extern void func_0930A0(char *buf, unsigned a, int (*f)(void *vertices, int capacity, void *list, void *context), int size, int b, int c, void (*g)(void *group));
extern int func_093278(char *buf);
void func_0724A0(void)
{
    char buf[16];
    if (D_001DFED4 < 0) {
        func_0930A0(buf, (D_0027F55C << 16) | 0xB0007059, func_072908, 0x1C, 0, -1, func_0728B0);
        D_001DFED4 = func_093278(buf);
    }
    if (D_001DFED8 < 0) {
        func_0930A0(buf, (D_0027F55C << 16) | 0x98007059, func_074050, 0x44, 0, -1, func_073C68);
        D_001DFED8 = func_093278(buf);
    }
    if (D_001DFEDC < 0) {
        func_0930A0(buf, (D_0027F5FC << 16) | 0x88007059, func_073448, 0x1C, 0, -1, func_0733A8);
        D_001DFEDC = func_093278(buf);
    }
}
