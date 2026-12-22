/* RAC5 role
 * Symbol: func_0C37F8
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_12BD48 clears the request fields of the menu and sets the
 *   target state to -1. func_129D40 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_00318C10.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0C37F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0C37F8 */
struct Obj;

extern unsigned long long D_00318C10;
extern void func_12BD48(struct Obj *menu);
extern void func_1296E0(int value);
extern int func_129D40(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0C37F8(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_12BD48(menu);
    func_1296E0(0);
    func_129D40();
    sceCdReadClock(&D_00318C10);
}
