/* RAC5 role
 * Symbol: func_191FD0
 * Name: GlowCard::update
 * Kind: recovered
 * Subsystem: Objects / Glow card
 * Confidence: high
 * Behavior: Per-frame update of a glow card: queues the function that draws
 *   the glow sprites of all paths.
 * Evidence: The class table of the module names this function as the update
 *   callback of GlowCard. func_0A1578 appends a callback with its flags from
 *   D_003E6C10 to the draw list, and func_192030 draws one sprite for every
 *   point of the listed paths.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x191FD0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x191FD0 */
extern int D_003E6C10;
extern void func_192030(void *context);
extern void func_0A1578(void (*fn)(void *context), int a1, int a2, int a3);

void func_191FD0(void)
{
    func_0A1578(func_192030, 0, D_003E6C10, 0);
}
