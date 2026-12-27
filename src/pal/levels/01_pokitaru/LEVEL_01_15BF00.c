/* RAC5 role
 * Symbol: func_15BF00
 * Name: StartCrabAnimation
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Sets the crab's nested counter to three and starts animation 14 with no
 *   blend delay.
 * Evidence: The crab state handler func_15C260 calls this step. func_07CD28 receives
 *   two zero floats. What the counter counts is unclear.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x15D218
 */
extern void func_07CD28(char *, int, int, int, float, float);

void func_15BF00(char *record)
{
    char *nested = *(char **)(record + 0x58);
    *(int *)(nested + 0x60) = 3;
    func_07CD28(record, 0xe, 0, 1, 0.0f, 0.0f);
}
