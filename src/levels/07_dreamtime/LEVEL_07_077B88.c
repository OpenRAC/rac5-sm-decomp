/* RAC5 role
 * Symbol: func_077B88
 * Name: InitDomeParticleGroups
 * Kind: inferred
 * Subsystem: Particles / Dome effect
 * Confidence: medium
 * Behavior: Creates the three particle groups of one effect when they do not
 *   exist yet and stores their numbers. Each group has a key with a texture
 *   and render bits, a draw and an update callback and a record size of 28 or
 *   68 bytes.
 * Evidence: func_0987D0 fills the key of a group and func_0989A8 returns the
 *   number of a group. func_077FF0 draws strips along an axis, func_079738
 *   flat beams and func_078B30 the rings of a dome. LEVEL_01:0x1B7DA8 calls it
 *   during its set-up. Which object owns the effect is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x077B88; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x077B88 */
extern int D_0020A3D4;
extern int D_0020A3D8;
extern int D_0020A3DC;
extern int D_002AD6DC;
extern int D_002AD77C;
extern int func_077FF0(void *vertices, int capacity, void *list, void *context);
extern void func_077F98(void *group);
extern int func_079738(void *vertices, int capacity, void *list, void *context);
extern void func_079350(void *group);
extern int func_078B30(void *vertices, int capacity, void *list, void *context);
extern void func_078A90(void *group);
extern void func_0987D0(char *buf, unsigned a, int (*f)(void *vertices, int capacity, void *list, void *context), int size, int b, int c, void (*g)(void *group));
extern int func_0989A8(char *buf);
void func_077B88(void)
{
    char buf[16];
    if (D_0020A3D4 < 0) {
        func_0987D0(buf, (D_002AD6DC << 16) | 0xB0007059, func_077FF0, 0x1C, 0, -1, func_077F98);
        D_0020A3D4 = func_0989A8(buf);
    }
    if (D_0020A3D8 < 0) {
        func_0987D0(buf, (D_002AD6DC << 16) | 0x98007059, func_079738, 0x44, 0, -1, func_079350);
        D_0020A3D8 = func_0989A8(buf);
    }
    if (D_0020A3DC < 0) {
        func_0987D0(buf, (D_002AD77C << 16) | 0x88007059, func_078B30, 0x1C, 0, -1, func_078A90);
        D_0020A3DC = func_0989A8(buf);
    }
}
