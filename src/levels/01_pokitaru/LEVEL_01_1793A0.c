/* RAC5 role
 * Symbol: func_1793A0
 * Name: GlowCard::update
 * Kind: recovered
 * Subsystem: Objects / Glow card
 * Confidence: high
 * Behavior: Per-frame update of a glow card: queues the function that draws
 *   the glow sprites of all paths.
 * Evidence: The class table of the module names this function as the update
 *   callback of GlowCard. func_0994D8 appends a callback with its flags from
 *   D_00395EC8 to the draw list, and func_179400 draws one sprite for every
 *   point of the listed paths.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1793A0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1793A0 */
extern int D_00395EC8;
extern void func_179400(void *context);
extern void func_0994D8(void (*fn)(void *context), int a1, int a2, int a3);

void func_1793A0(void)
{
    func_0994D8(func_179400, 0, D_00395EC8, 0);
}
