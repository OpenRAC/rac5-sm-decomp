/* RAC5 role
 * Symbol: func_066B08
 * Name: InitDomeParticleGroups
 * Kind: inferred
 * Subsystem: Particles / Dome effect
 * Confidence: medium
 * Behavior: Creates the three particle groups of one effect when they do not
 *   exist yet and stores their numbers. Each group has a key with a texture
 *   and render bits, a draw and an update callback and a record size of 28 or
 *   68 bytes.
 * Evidence: func_0879E0 fills the key of a group and func_087BB8 returns the
 *   number of a group. func_066F70 draws strips along an axis, func_0686B8
 *   flat beams and func_067AB0 the rings of a dome. LEVEL_01:0x1B7DA8 calls it
 *   during its set-up. Which object owns the effect is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x066B08; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x066B08 */
extern int D_001A4CA4;
extern int D_001A4CA8;
extern int D_001A4CAC;
extern int D_0024E3DC;
extern int D_0024E47C;
extern int func_066F70(void *vertices, int capacity, void *list, void *context);
extern void func_066F18(void *group);
extern int func_0686B8(void *vertices, int capacity, void *list, void *context);
extern void func_0682D0(void *group);
extern int func_067AB0(void *vertices, int capacity, void *list, void *context);
extern void func_067A10(void *group);
extern void func_0879E0(char *buf, unsigned a, int (*f)(void *vertices, int capacity, void *list, void *context), int size, int b, int c, void (*g)(void *group));
extern int func_087BB8(char *buf);
void func_066B08(void)
{
    char buf[16];
    if (D_001A4CA4 < 0) {
        func_0879E0(buf, (D_0024E3DC << 16) | 0xB0007059, func_066F70, 0x1C, 0, -1, func_066F18);
        D_001A4CA4 = func_087BB8(buf);
    }
    if (D_001A4CA8 < 0) {
        func_0879E0(buf, (D_0024E3DC << 16) | 0x98007059, func_0686B8, 0x44, 0, -1, func_0682D0);
        D_001A4CA8 = func_087BB8(buf);
    }
    if (D_001A4CAC < 0) {
        func_0879E0(buf, (D_0024E47C << 16) | 0x88007059, func_067AB0, 0x1C, 0, -1, func_067A10);
        D_001A4CAC = func_087BB8(buf);
    }
}
