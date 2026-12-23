/* RAC5 role
 * Symbol: func_1A5B38
 * Name: PsychicBomb::level_setup
 * Kind: recovered
 * Subsystem: Quodrona / Psychic bomb
 * Confidence: high
 * Behavior: Prepares the psychic bomb at the start of the level: it looks up
 *   the particle group of its ribbon, keeps the number and prepares entry 5 of
 *   the effect table.
 * Evidence: The class table of the module names this function as the
 *   level_setup callback of PsychicBomb. func_108CE0 returns the number of a
 *   group for a texture and render bits, func_109060 builds the vertex strip
 *   of a ribbon, func_108CA8 moves its texture and func_0EF088 prepares an
 *   entry of an effect table.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A5B38; one complete USA placement
 */

/* LEVEL_10.REL:0x1A5B38 */
extern int D_0021192C;
extern int D_002A11F4;
extern int func_109060(void *vertices, int capacity, void *list, void *context);
extern void func_108CA8(void *group);
extern int func_108CE0(int a0, int a1, int a2, int a3, int t0, int t1, void *t2, void *t3);
extern void func_0EF088(int index);

void func_1A5B38(void)
{
    int *p = &D_0021192C;

    *p = func_108CE0(0x1C, D_002A11F4, 0, 0, 0, 1, func_109060, func_108CA8);
    func_0EF088(5);
}
