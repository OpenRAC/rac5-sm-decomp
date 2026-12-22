/* RAC5 role
 * Symbol: func_0B7B68
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_111D48 clears the request fields of the menu and sets the
 *   target state to -1. func_1103D8 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_00279DD0.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B7B68; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B7B68 */
struct Obj;

extern unsigned long long D_00279DD0;
extern void func_111D48(struct Obj *menu);
extern void func_10FD98(int value);
extern int func_1103D8(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0B7B68(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_111D48(menu);
    func_10FD98(0);
    func_1103D8();
    sceCdReadClock(&D_00279DD0);
}
