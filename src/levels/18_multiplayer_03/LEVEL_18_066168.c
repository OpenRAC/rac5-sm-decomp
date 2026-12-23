/* RAC5 role
 * Symbol: func_066168
 * Name: InitDomeParticleGroups
 * Kind: inferred
 * Subsystem: Particles / Dome effect
 * Confidence: medium
 * Behavior: Creates the three particle groups of one effect when they do not
 *   exist yet and stores their numbers. Each group has a key with a texture
 *   and render bits, a draw and an update callback and a record size of 28 or
 *   68 bytes.
 * Evidence: func_086E78 fills the key of a group and func_087050 returns the
 *   number of a group. func_0665D0 draws strips along an axis, func_067D18
 *   flat beams and func_067110 the rings of a dome. LEVEL_01:0x1B7DA8 calls it
 *   during its set-up. Which object owns the effect is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x066168; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x066168 */
extern int D_001A4FA4;
extern int D_001A4FA8;
extern int D_001A4FAC;
extern int D_0024E5DC;
extern int D_0024E67C;
extern int func_0665D0(void *vertices, int capacity, void *list, void *context);
extern void func_066578(void *group);
extern int func_067D18(void *vertices, int capacity, void *list, void *context);
extern void func_067930(void *group);
extern int func_067110(void *vertices, int capacity, void *list, void *context);
extern void func_067070(void *group);
extern void func_086E78(char *buf, unsigned a, int (*f)(void *vertices, int capacity, void *list, void *context), int size, int b, int c, void (*g)(void *group));
extern int func_087050(char *buf);
void func_066168(void)
{
    char buf[16];
    if (D_001A4FA4 < 0) {
        func_086E78(buf, (D_0024E5DC << 16) | 0xB0007059, func_0665D0, 0x1C, 0, -1, func_066578);
        D_001A4FA4 = func_087050(buf);
    }
    if (D_001A4FA8 < 0) {
        func_086E78(buf, (D_0024E5DC << 16) | 0x98007059, func_067D18, 0x44, 0, -1, func_067930);
        D_001A4FA8 = func_087050(buf);
    }
    if (D_001A4FAC < 0) {
        func_086E78(buf, (D_0024E67C << 16) | 0x88007059, func_067110, 0x1C, 0, -1, func_067070);
        D_001A4FAC = func_087050(buf);
    }
}
