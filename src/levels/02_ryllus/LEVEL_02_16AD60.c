/* RAC5 role
 * Symbol: func_16AD60
 * Name: RunClankBotCommonState
 * Kind: inferred
 * Subsystem: Moby classes / ClankBot
 * Confidence: low
 * Behavior: State function of Clank as a carried bot. Passes the object to
 *   func_169508.
 * Evidence: The update function of the ClankBot class calls this function
 *   for one of its states. func_169508 is not described yet.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16AD60; one complete USA placement
 */

/* LEVEL_02.REL:0x16AD60 */
extern void func_169508(void *object);

void func_16AD60(void *object) {
    func_169508(object);
}
