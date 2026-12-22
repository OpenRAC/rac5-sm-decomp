/* RAC5 role
 * Symbol: func_0BFC98
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_126DF0 clears the request fields of the menu and sets the
 *   target state to -1. func_124DE8 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_002FD2D0.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0BFC98; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0BFC98 */
struct Obj;

extern unsigned long long D_002FD2D0;
extern void func_126DF0(struct Obj *menu);
extern void func_124788(int value);
extern int func_124DE8(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0BFC98(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_126DF0(menu);
    func_124788(0);
    func_124DE8();
    sceCdReadClock(&D_002FD2D0);
}
