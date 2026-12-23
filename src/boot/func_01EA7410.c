/* RAC5 role
 * Symbol: func_01EA7410
 * Name: IdleOnReadCallbacks
 * Kind: descriptive
 * Subsystem: Bink / File reader
 * Confidence: high
 * Behavior: Gives waiting time to the background callbacks through the
 *   callback library.
 * Evidence: Last of the four functions that BinkOpen stores in its reader
 *   record; it only calls RADCB_idle_on_callbacks.
 * Scope: SCUS_976.15, BOOT 0x01EA7410, one placement
 */

/* USA boot 0x01EA7410, 28 bytes. */
extern void RADCB_idle_on_callbacks(void);

void func_01EA7410(void)
{
    RADCB_idle_on_callbacks();
}
