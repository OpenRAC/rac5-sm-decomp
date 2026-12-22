/* RAC5 role
 * Symbol: func_0C8EF8
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_135678 clears the request fields of the menu and sets the
 *   target state to -1. func_133670 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_0032BE90.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0C8EF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0C8EF8 */
struct Obj;

extern unsigned long long D_0032BE90;
extern void func_135678(struct Obj *menu);
extern void func_133010(int value);
extern int func_133670(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0C8EF8(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_135678(menu);
    func_133010(0);
    func_133670();
    sceCdReadClock(&D_0032BE90);
}
