/* RAC5 role
 * Symbol: func_17F6B8
 * Name: IntMachine::level_setup
 * Kind: recovered
 * Subsystem: Quodrona / Machine
 * Confidence: high
 * Behavior: Prepares the machine at the start of the level: it looks up the
 *   particle group of its beam and keeps the number.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of IntMachine. func_108CE0 returns the number of a
 *   group for a texture and render bits, func_1085A8 builds the vertex strip
 *   of a beam and func_108CA8 moves the texture of the beam.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x17F6B8; one complete USA placement
 */

/* LEVEL_10.REL:0x17F6B8 */
extern int D_00210A84;
extern int D_002A11F0;
extern int func_1085A8(void *vertices, int capacity, void *list, void *context);
extern void func_108CA8(void *group);
extern int func_108CE0(int a0, int a1, int a2, int a3, int t0, int t1, void *t2, void *t3);

void func_17F6B8(void)
{
    int *p = &D_00210A84;

    *p = func_108CE0(0x1C, D_002A11F0, 0, 0, 0, 1, func_1085A8, func_108CA8);
}
