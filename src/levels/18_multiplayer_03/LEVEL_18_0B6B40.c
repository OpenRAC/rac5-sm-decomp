/* RAC5 role
 * Symbol: func_0B6B40
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_1109F8 clears the request fields of the menu and sets the
 *   target state to -1. func_10F088 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_0027A150.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0B6B40; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0B6B40 */
struct Obj;

extern unsigned long long D_0027A150;
extern void func_1109F8(struct Obj *menu);
extern void func_10EA48(int value);
extern int func_10F088(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0B6B40(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_1109F8(menu);
    func_10EA48(0);
    func_10F088();
    sceCdReadClock(&D_0027A150);
}
