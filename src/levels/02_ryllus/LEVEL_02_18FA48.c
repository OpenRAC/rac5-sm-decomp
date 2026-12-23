/* RAC5 role
 * Symbol: func_18FA48
 * Name: GlowCard::update
 * Kind: recovered
 * Subsystem: Objects / Glow card
 * Confidence: high
 * Behavior: Per-frame update of a glow card: queues the function that draws
 *   the glow sprites of all paths.
 * Evidence: The class table of the module names this function as the update
 *   callback of GlowCard. func_09FBA8 appends a callback with its flags from
 *   D_003ADF28 to the draw list, and func_18FAA8 draws one sprite for every
 *   point of the listed paths.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x18FA48; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x18FA48 */
extern int D_003ADF28;
extern void func_18FAA8(void *context);
extern void func_09FBA8(void (*fn)(void *context), int a1, int a2, int a3);

void func_18FA48(void)
{
    func_09FBA8(func_18FAA8, 0, D_003ADF28, 0);
}
