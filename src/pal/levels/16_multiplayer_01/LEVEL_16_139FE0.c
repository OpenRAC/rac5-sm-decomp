/* RAC5 role
 * Symbol: func_139FE0
 * Name: ChooseCrabDelay
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Returns a random delay from 37 through 74 ticks.
 * Evidence: func_138540 counts down the crab timer and func_1394D0 selects its state.
 *   The remainder modulo 38 gives 38 possible delays.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x13B278
 */
extern int rand(void);

int func_139FE0(void)
{
    return rand() % 0x26 + 0x25;
}
