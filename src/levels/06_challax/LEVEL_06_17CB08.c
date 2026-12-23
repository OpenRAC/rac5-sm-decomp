/* RAC5 role
 * Symbol: func_17CB08
 * Name: RequestStateAfterMovie
 * Kind: descriptive
 * Subsystem: Movies / Callbacks
 * Confidence: high
 * Behavior: Completion callback of a movie: requests game state 8. The
 *   context, the object that started the movie, is not read.
 * Evidence: LEVEL_06:0x17CA78 passes this function with its object when it
 *   starts movie 1 of bank 6. func_0165B0 stores state 8 with the argument 0
 *   in the global state request. What state 8 stands for is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x17CB08; one complete USA placement
 */

/* LEVEL_06.REL:0x17CB08 */
extern void func_0165B0(void);

void func_17CB08(void *context)
{
    func_0165B0();
}
