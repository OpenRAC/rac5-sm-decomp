/* RAC5 role
 * Symbol: func_01A228
 * Name: InitSharedState
 * Kind: descriptive
 * Subsystem: Startup / Shared state
 * Confidence: high
 * Behavior: Sets up the shared state of the game at the start of a level. It
 *   calls an empty hook and takes the state over for the current thread, then
 *   installs the options block at 0x3C0 and the player block at 0x14320 of the
 *   shared state without forcing a reset.
 * Evidence: func_02A3E0 stores the thread number in the shared state
 *   D_00280628, func_0276F0 sets the defaults of the options block, and
 *   func_0278D0 sets the defaults of both player records. The start-up
 *   function at LEVEL_01:0x0196F8 calls this function.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x01A228; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x01A228 */
extern int D_00280628;
extern void func_029BC8(void);
extern int func_02A3E0(void);
extern void func_0276F0(unsigned int g, int arg);
extern void func_0278D0(void *state, int reset);
extern int func_0E2410(int key, int state, int arg);

void func_01A228(void)
{
    func_029BC8();
    func_02A3E0();
    func_0276F0(D_00280628 + 0x3C0, 0);
    func_0278D0((void *)(D_00280628 + 0x14320), 0);
}

/* LEVEL_01:0x019890 -- reports a status code unless the argument is 1. */
/* RAC5 role
 * Symbol: func_01A280
 * Name: ReportStatusUnlessOne
 * Kind: descriptive
 * Subsystem: Startup / Status
 * Confidence: medium
 * Behavior: Posts the status change 0x30D with the argument 0x21A under key
 *   4 to the message queue of the shared state, except when the argument is 1.
 * Evidence: func_0E2410 updates the pending entry of a key or queues a new
 *   message. No caller is known, and the meaning of the two numbers is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x01A280; one complete USA placement
 */
void func_01A280(int a0)
{
    if (a0 != 0) {
        if (a0 == 1) {
            return;
        }
    }
    func_0E2410(4, 0x30D, 0x21A);
}
