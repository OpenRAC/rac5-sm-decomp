/* RAC5 role
 * Symbol: func_0A2098
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_0E4B30 clears the request fields of the menu and sets the
 *   target state to -1. func_0E31C0 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_0019D610.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A2098; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A2098 */
struct Obj;

extern unsigned long long D_0019D610;
extern void func_0E4B30(struct Obj *menu);
extern void func_0E2B80(int value);
extern int func_0E31C0(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0A2098(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_0E4B30(menu);
    func_0E2B80(0);
    func_0E31C0();
    sceCdReadClock(&D_0019D610);
}
