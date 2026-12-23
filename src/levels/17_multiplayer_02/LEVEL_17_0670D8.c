/* RAC5 role
 * Symbol: func_0670D8
 * Name: InitDomeParticleGroups
 * Kind: inferred
 * Subsystem: Particles / Dome effect
 * Confidence: medium
 * Behavior: Creates the three particle groups of one effect when they do not
 *   exist yet and stores their numbers. Each group has a key with a texture
 *   and render bits, a draw and an update callback and a record size of 28 or
 *   68 bytes.
 * Evidence: func_087F70 fills the key of a group and func_088148 returns the
 *   number of a group. func_067540 draws strips along an axis, func_068C88
 *   flat beams and func_068080 the rings of a dome. LEVEL_01:0x1B7DA8 calls it
 *   during its set-up. Which object owns the effect is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0670D8; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0670D8 */
extern int D_00197124;
extern int D_00197128;
extern int D_0019712C;
extern int D_0023F55C;
extern int D_0023F5FC;
extern int func_067540(void *vertices, int capacity, void *list, void *context);
extern void func_0674E8(void *group);
extern int func_068C88(void *vertices, int capacity, void *list, void *context);
extern void func_0688A0(void *group);
extern int func_068080(void *vertices, int capacity, void *list, void *context);
extern void func_067FE0(void *group);
extern void func_087F70(char *buf, unsigned a, int (*f)(void *vertices, int capacity, void *list, void *context), int size, int b, int c, void (*g)(void *group));
extern int func_088148(char *buf);
void func_0670D8(void)
{
    char buf[16];
    if (D_00197124 < 0) {
        func_087F70(buf, (D_0023F55C << 16) | 0xB0007059, func_067540, 0x1C, 0, -1, func_0674E8);
        D_00197124 = func_088148(buf);
    }
    if (D_00197128 < 0) {
        func_087F70(buf, (D_0023F55C << 16) | 0x98007059, func_068C88, 0x44, 0, -1, func_0688A0);
        D_00197128 = func_088148(buf);
    }
    if (D_0019712C < 0) {
        func_087F70(buf, (D_0023F5FC << 16) | 0x88007059, func_068080, 0x1C, 0, -1, func_067FE0);
        D_0019712C = func_088148(buf);
    }
}
