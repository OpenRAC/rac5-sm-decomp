/* RAC5 role
 * Symbol: func_0CF808
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_13BA28 clears the request fields of the menu and sets the
 *   target state to -1. func_139A20 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_00343390.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0CF808; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0CF808 */
struct Obj;

extern unsigned long long D_00343390;
extern void func_13BA28(struct Obj *menu);
extern void func_1393C0(int value);
extern int func_139A20(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0CF808(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_13BA28(menu);
    func_1393C0(0);
    func_139A20();
    sceCdReadClock(&D_00343390);
}
