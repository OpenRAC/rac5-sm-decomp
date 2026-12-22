/* RAC5 role
 * Symbol: func_0D3E20
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_146BB0 clears the request fields of the menu and sets the
 *   target state to -1. func_144BA8 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_0037B110.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0D3E20; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0D3E20 */
struct Obj;

extern unsigned long long D_0037B110;
extern void func_146BB0(struct Obj *menu);
extern void func_144548(int value);
extern int func_144BA8(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0D3E20(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_146BB0(menu);
    func_144548(0);
    func_144BA8();
    sceCdReadClock(&D_0037B110);
}
