/* RAC5 role
 * Symbol: func_0CAF58
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_138678 clears the request fields of the menu and sets the
 *   target state to -1. func_136670 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_00341790.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0CAF58; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0CAF58 */
struct Obj;

extern unsigned long long D_00341790;
extern void func_138678(struct Obj *menu);
extern void func_136010(int value);
extern int func_136670(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0CAF58(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_138678(menu);
    func_136010(0);
    func_136670();
    sceCdReadClock(&D_00341790);
}
