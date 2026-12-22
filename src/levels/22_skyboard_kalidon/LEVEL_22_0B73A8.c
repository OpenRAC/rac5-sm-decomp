/* RAC5 role
 * Symbol: func_0B73A8
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_10CB48 clears the request fields of the menu and sets the
 *   target state to -1. func_10AB40 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_00281A50.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0B73A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0B73A8 */
struct Obj;

extern unsigned long long D_00281A50;
extern void func_10CB48(struct Obj *menu);
extern void func_10A4E0(int value);
extern int func_10AB40(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0B73A8(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_10CB48(menu);
    func_10A4E0(0);
    func_10AB40();
    sceCdReadClock(&D_00281A50);
}
