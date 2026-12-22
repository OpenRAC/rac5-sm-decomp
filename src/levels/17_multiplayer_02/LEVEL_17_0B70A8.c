/* RAC5 role
 * Symbol: func_0B70A8
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_1112C0 clears the request fields of the menu and sets the
 *   target state to -1. func_10F950 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_0026B0D0.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0B70A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0B70A8 */
struct Obj;

extern unsigned long long D_0026B0D0;
extern void func_1112C0(struct Obj *menu);
extern void func_10F310(int value);
extern int func_10F950(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0B70A8(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_1112C0(menu);
    func_10F310(0);
    func_10F950();
    sceCdReadClock(&D_0026B0D0);
}
