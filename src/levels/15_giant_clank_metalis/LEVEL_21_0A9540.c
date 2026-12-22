/* RAC5 role
 * Symbol: func_0A9540
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_0F4540 clears the request fields of the menu and sets the
 *   target state to -1. func_0F2538 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_002436D0.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0A9540; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0A9540 */
struct Obj;

extern unsigned long long D_002436D0;
extern void func_0F4540(struct Obj *menu);
extern void func_0F1ED8(int value);
extern int func_0F2538(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0A9540(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_0F4540(menu);
    func_0F1ED8(0);
    func_0F2538();
    sceCdReadClock(&D_002436D0);
}
