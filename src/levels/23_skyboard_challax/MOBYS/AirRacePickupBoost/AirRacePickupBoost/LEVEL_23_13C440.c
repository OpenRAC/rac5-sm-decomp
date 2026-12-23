/* RAC5 role
 * Symbol: func_13C440
 * Name: UpdatePickupBoostClass
 * Kind: descriptive
 * Subsystem: Moby / Air race pickup boost
 * Confidence: high
 * Behavior: Runs the two per-frame steps of the AirRacePickupBoost class: it
 *   flags the queued pickups that pass the view test and empties the queue,
 *   then advances the wave and rebuilds its colors. It takes no argument and
 *   returns nothing.
 * Evidence: The body is two calls, func_13B2B0 and func_13BF38, whose
 *   accepted sources belong to the same class. The place that calls this
 *   function is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x13C440; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x13C440 */
extern void func_13B2B0(void);
extern void func_13BF38(void);

void func_13C440(void)
{
    func_13B2B0();
    func_13BF38();
}
