/* RAC5 role
 * Symbol: func_0CE710
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_141AF8 clears the request fields of the menu and sets the
 *   target state to -1. func_13FAF0 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_00346690.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0CE710; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0CE710 */
struct Obj;

extern unsigned long long D_00346690;
extern void func_141AF8(struct Obj *menu);
extern void func_13F490(int value);
extern int func_13FAF0(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0CE710(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_141AF8(menu);
    func_13F490(0);
    func_13FAF0();
    sceCdReadClock(&D_00346690);
}
