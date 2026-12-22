/* RAC5 role
 * Symbol: func_015FA8
 * Name: InitSharedState
 * Kind: descriptive
 * Subsystem: Startup / Shared state
 * Confidence: high
 * Behavior: Sets up the shared state of the game at the start of a level. It
 *   calls an empty hook and takes the state over for the current thread, then
 *   installs the options block at 0x3C0 and the player block at 0x14320 of the
 *   shared state without forcing a reset.
 * Evidence: func_024400 stores the thread number in the shared state
 *   D_00182FA8, func_021A58 sets the defaults of the options block, and
 *   func_021C38 sets the defaults of both player records. The start-up
 *   function at LEVEL_01:0x0196F8 calls this function.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x015FA8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x015FA8 */
extern int D_00182FA8;
extern void func_023BE8(void);
extern int func_024400(void);
extern void func_021A58(unsigned int g, int arg);
extern void func_021C38(void *state, int reset);
extern int func_0C5980(int key, int state, int arg);

void func_015FA8(void)
{
    func_023BE8();
    func_024400();
    func_021A58(D_00182FA8 + 0x3C0, 0);
    func_021C38((void *)(D_00182FA8 + 0x14320), 0);
}

/* LEVEL_01:0x019890 -- reports a status code unless the argument is 1. */
/* RAC5 role
 * Symbol: func_016000
 * Name: ReportStatusUnlessOne
 * Kind: descriptive
 * Subsystem: Startup / Status
 * Confidence: medium
 * Behavior: Posts the status change 0x30D with the argument 0x21A under key
 *   4 to the message queue of the shared state, except when the argument is 1.
 * Evidence: func_0C5980 updates the pending entry of a key or queues a new
 *   message. No caller is known, and the meaning of the two numbers is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x016000; one complete USA placement
 */
void func_016000(int a0)
{
    if (a0 != 0) {
        if (a0 == 1) {
            return;
        }
    }
    func_0C5980(4, 0x30D, 0x21A);
}
