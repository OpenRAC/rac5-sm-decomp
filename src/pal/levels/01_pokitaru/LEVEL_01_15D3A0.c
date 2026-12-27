/* RAC5 role
 * Symbol: func_15D3A0
 * Name: ChooseCrabDelay
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Returns a random delay from 37 through 74 ticks.
 * Evidence: func_15A560 counts down the crab timer and func_15C260 selects its state.
 *   The remainder modulo 38 gives 38 possible delays.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x15E6C0
 */
extern int rand(void);

int func_15D3A0(void)
{
    return rand() % 0x26 + 0x25;
}
