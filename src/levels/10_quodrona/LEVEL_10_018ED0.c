/* RAC5 role
 * Symbol: func_018ED0
 * Name: InitSharedState
 * Kind: descriptive
 * Subsystem: Startup / Shared state
 * Confidence: high
 * Behavior: Sets up the shared state of the game at the start of a level. It
 *   calls an empty hook and takes the state over for the current thread, then
 *   installs the options block at 0x3C0 and the player block at 0x14320 of the
 *   shared state without forcing a reset.
 * Evidence: func_029C40 stores the thread number in the shared state
 *   D_0023A7A8, func_0269A8 sets the defaults of the options block, and
 *   func_026B88 sets the defaults of both player records. The start-up
 *   function at LEVEL_01:0x0196F8 calls this function.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x018ED0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x018ED0 */
extern int D_0023A7A8;
extern void func_029428(void);
extern int func_029C40(void);
extern void func_0269A8(unsigned int g, int arg);
extern void func_026B88(void *state, int reset);
extern int func_0D8880(int key, int state, int arg);

void func_018ED0(void)
{
    func_029428();
    func_029C40();
    func_0269A8(D_0023A7A8 + 0x3C0, 0);
    func_026B88((void *)(D_0023A7A8 + 0x14320), 0);
}

/* LEVEL_01:0x019890 -- reports a status code unless the argument is 1. */
/* RAC5 role
 * Symbol: func_018F28
 * Name: ReportStatusUnlessOne
 * Kind: descriptive
 * Subsystem: Startup / Status
 * Confidence: medium
 * Behavior: Posts the status change 0x30D with the argument 0x21A under key
 *   4 to the message queue of the shared state, except when the argument is 1.
 * Evidence: func_0D8880 updates the pending entry of a key or queues a new
 *   message. No caller is known, and the meaning of the two numbers is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x018F28; one complete USA placement
 */
void func_018F28(int a0)
{
    if (a0 != 0) {
        if (a0 == 1) {
            return;
        }
    }
    func_0D8880(4, 0x30D, 0x21A);
}
