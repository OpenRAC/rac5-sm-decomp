/* RAC5 role
 * Symbol: func_0C27C0
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_12B178 clears the request fields of the menu and sets the
 *   target state to -1. func_129170 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_002F7D50.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0C27C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0C27C0 */
struct Obj;

extern unsigned long long D_002F7D50;
extern void func_12B178(struct Obj *menu);
extern void func_128B10(int value);
extern int func_129170(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0C27C0(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_12B178(menu);
    func_128B10(0);
    func_129170();
    sceCdReadClock(&D_002F7D50);
}
