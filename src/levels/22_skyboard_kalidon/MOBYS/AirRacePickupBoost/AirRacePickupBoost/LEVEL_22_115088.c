/* RAC5 role
 * Symbol: func_115088
 * Name: UpdatePickupBoostClass
 * Kind: descriptive
 * Subsystem: Moby / Air race pickup boost
 * Confidence: high
 * Behavior: Runs the two per-frame steps of the AirRacePickupBoost class: it
 *   flags the queued pickups that pass the view test and empties the queue,
 *   then advances the wave and rebuilds its colors. It takes no argument and
 *   returns nothing.
 * Evidence: The body is two calls, func_113EF8 and func_114B80, whose
 *   accepted sources belong to the same class. The place that calls this
 *   function is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x115088; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x115088 */
extern void func_113EF8(void);
extern void func_114B80(void);

void func_115088(void)
{
    func_113EF8();
    func_114B80();
}
