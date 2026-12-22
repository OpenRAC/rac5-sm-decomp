/* RAC5 role
 * Symbol: func_0C74A0
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_130FF0 clears the request fields of the menu and sets the
 *   target state to -1. func_12EFE8 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_00317D50.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0C74A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0C74A0 */
struct Obj;

extern unsigned long long D_00317D50;
extern void func_130FF0(struct Obj *menu);
extern void func_12E988(int value);
extern int func_12EFE8(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0C74A0(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_130FF0(menu);
    func_12E988(0);
    func_12EFE8();
    sceCdReadClock(&D_00317D50);
}
