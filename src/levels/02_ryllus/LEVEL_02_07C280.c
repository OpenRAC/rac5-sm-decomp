/* RAC5 role
 * Symbol: func_07C280
 * Name: InitDomeParticleGroups
 * Kind: inferred
 * Subsystem: Particles / Dome effect
 * Confidence: medium
 * Behavior: Creates the three particle groups of one effect when they do not
 *   exist yet and stores their numbers. Each group has a key with a texture
 *   and render bits, a draw and an update callback and a record size of 28 or
 *   68 bytes.
 * Evidence: func_09D018 fills the key of a group and func_09D1F0 returns the
 *   number of a group. func_07C6E8 draws strips along an axis, func_07DE30
 *   flat beams and func_07D228 the rings of a dome. LEVEL_01:0x1B7DA8 calls it
 *   during its set-up. Which object owns the effect is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x07C280; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x07C280 */
extern int D_0020B094;
extern int D_0020B098;
extern int D_0020B09C;
extern int D_002AF2DC;
extern int D_002AF37C;
extern int func_07C6E8(void *vertices, int capacity, void *list, void *context);
extern void func_07C690(void *group);
extern int func_07DE30(void *vertices, int capacity, void *list, void *context);
extern void func_07DA48(void *group);
extern int func_07D228(void *vertices, int capacity, void *list, void *context);
extern void func_07D188(void *group);
extern void func_09D018(char *buf, unsigned a, int (*f)(void *vertices, int capacity, void *list, void *context), int size, int b, int c, void (*g)(void *group));
extern int func_09D1F0(char *buf);
void func_07C280(void)
{
    char buf[16];
    if (D_0020B094 < 0) {
        func_09D018(buf, (D_002AF2DC << 16) | 0xB0007059, func_07C6E8, 0x1C, 0, -1, func_07C690);
        D_0020B094 = func_09D1F0(buf);
    }
    if (D_0020B098 < 0) {
        func_09D018(buf, (D_002AF2DC << 16) | 0x98007059, func_07DE30, 0x44, 0, -1, func_07DA48);
        D_0020B098 = func_09D1F0(buf);
    }
    if (D_0020B09C < 0) {
        func_09D018(buf, (D_002AF37C << 16) | 0x88007059, func_07D228, 0x1C, 0, -1, func_07D188);
        D_0020B09C = func_09D1F0(buf);
    }
}
