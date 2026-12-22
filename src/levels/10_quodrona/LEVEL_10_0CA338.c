/* RAC5 role
 * Symbol: func_0CA338
 * Name: BeginTimedCardRequest
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: medium
 * Behavior: Resets the menu's pending state request, clears an option byte
 *   and asks the memory card control block to start request 12. It then stores
 *   the current clock in a global. The result of the request is ignored.
 * Evidence: func_1334F8 clears the request fields of the menu and sets the
 *   target state to -1. func_1314F0 refuses while the card is busy and
 *   otherwise writes 12 to the control block. sceCdReadClock fills D_00335290.
 *   What request 12 does and which code reads the stored clock are unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0CA338; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0CA338 */
struct Obj;

extern unsigned long long D_00335290;
extern void func_1334F8(struct Obj *menu);
extern void func_130E70(int value);
extern int func_1314F0(void);
extern int sceCdReadClock(unsigned long long *clock);

void func_0CA338(struct Obj *menu)
{
    unsigned long long tmp[2];
    func_1334F8(menu);
    func_130E70(0);
    func_1314F0();
    sceCdReadClock(&D_00335290);
}
