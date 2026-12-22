/* RAC5 role
 * Symbol: func_0C8CE0
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_133A40 clears the request fields of the menu and sets the
 *   target state to -1. func_131A38 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_00346D10.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0C8CE0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0C8CE0 */
struct Obj;

extern unsigned long long D_00346D10;
extern void func_133A40(struct Obj *menu);
extern void func_1313D8(int value);
extern int func_131A38(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0C8CE0(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_133A40(menu);
    func_1313D8(0);
    func_131A38();
    sceCdReadClock(&D_00346D10);
}
