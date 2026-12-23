/* RAC5 role
 * Symbol: func_19AD80
 * Name: Otto::level_setup
 * Kind: recovered
 * Subsystem: Quodrona / Otto
 * Confidence: high
 * Behavior: Prepares the boss Otto at the start of the level: it looks up
 *   the particle group of his ribbon, keeps the number and turns 15 sound keys
 *   into addresses.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of Otto. func_108CE0 returns the number of a group
 *   for a texture and render bits, func_109060 builds the vertex strip of a
 *   ribbon, func_108CA8 moves its texture, and func_127E68 resolves the keys
 *   of D_0022DE68 into D_003A02C8.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19AD80; one complete USA placement
 */

/* LEVEL_10.REL:0x19AD80 */
extern int D_002A11F0;
extern int D_002117EC;
extern int D_003A02C8[];
extern int D_0022DE68[];

extern int func_109060(void *vertices, int capacity, void *list, void *context);
extern void func_108CA8(void *group);
extern int func_108CE0(int kind, int value, int a, int b, int c, int d, int (*handler)(void *vertices, int capacity, void *list, void *context), void (*cleanup)(void *group));
extern void func_127E68(int *dst, int *src, int n);

void func_19AD80(void)
{
    int *slot = &D_002117EC;

    *slot = func_108CE0(0x1C, D_002A11F0, 0, 0, 0, 1, func_109060, func_108CA8);
    func_127E68(D_003A02C8, D_0022DE68, 0xF);
}
