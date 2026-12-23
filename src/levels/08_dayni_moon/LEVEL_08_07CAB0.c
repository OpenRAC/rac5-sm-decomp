/* RAC5 role
 * Symbol: func_07CAB0
 * Name: InitDomeParticleGroups
 * Kind: inferred
 * Subsystem: Particles / Dome effect
 * Confidence: medium
 * Behavior: Creates the three particle groups of one effect when they do not
 *   exist yet and stores their numbers. Each group has a key with a texture
 *   and render bits, a draw and an update callback and a record size of 28 or
 *   68 bytes.
 * Evidence: func_09E868 fills the key of a group and func_09EA40 returns the
 *   number of a group. func_07CFB8 draws strips along an axis, func_07E700
 *   flat beams and func_07DAF8 the rings of a dome. LEVEL_01:0x1B7DA8 calls it
 *   during its set-up. Which object owns the effect is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x07CAB0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x07CAB0 */
extern int D_0023EF94;
extern int D_0023EF98;
extern int D_0023EF9C;
extern int D_002E705C;
extern int D_002E70FC;
extern int func_07CFB8(void *vertices, int capacity, void *list, void *context);
extern void func_07CF60(void *group);
extern int func_07E700(void *vertices, int capacity, void *list, void *context);
extern void func_07E318(void *group);
extern int func_07DAF8(void *vertices, int capacity, void *list, void *context);
extern void func_07DA58(void *group);
extern void func_09E868(char *buf, unsigned a, int (*f)(void *vertices, int capacity, void *list, void *context), int size, int b, int c, void (*g)(void *group));
extern int func_09EA40(char *buf);
void func_07CAB0(void)
{
    char buf[16];
    if (D_0023EF94 < 0) {
        func_09E868(buf, (D_002E705C << 16) | 0xB0007059, func_07CFB8, 0x1C, 0, -1, func_07CF60);
        D_0023EF94 = func_09EA40(buf);
    }
    if (D_0023EF98 < 0) {
        func_09E868(buf, (D_002E705C << 16) | 0x98007059, func_07E700, 0x44, 0, -1, func_07E318);
        D_0023EF98 = func_09EA40(buf);
    }
    if (D_0023EF9C < 0) {
        func_09E868(buf, (D_002E70FC << 16) | 0x88007059, func_07DAF8, 0x1C, 0, -1, func_07DA58);
        D_0023EF9C = func_09EA40(buf);
    }
}
