/* RAC5 role
 * Symbol: func_158CC8
 * Name: MP04Controller_Deactivate
 * Kind: descriptive
 * Subsystem: Multiplayer / Level controller
 * Confidence: high
 * Behavior: Ends the controller of the level: shuts down the object that its
 *   state record refers to, when there is one.
 * Evidence: The class table names this callback MP04Controller::deactivate.
 *   func_06F9A8 calls the release callback of the class and marks the object
 *   as ended.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x158CC8; one complete USA placement
 */

/* LEVEL_19.REL:0x158CC8 */
extern void func_06F9A8(void *object, int enable);

void func_158CC8(char *record)
{
    char *state = *(char **)(record + 0x58);
    void *target = *(void **)state;

    if (target != 0) {
        func_06F9A8(target, 1);
    }
}
