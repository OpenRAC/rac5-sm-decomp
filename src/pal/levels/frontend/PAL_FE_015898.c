/* RAC5 role
 * Symbol: func_PAL_FE_015898
 * Name: StartLanguageMenu
 * Kind: descriptive
 * Subsystem: Frontend / Language selection
 * Confidence: high
 * Behavior: Initializes the highlight and handles input once.
 * Evidence: The draw routine reads the same fade record through func_011FD8.
 * Scope: SCES_550.19, FRONTEND.REL + 0x015898
 */

extern char D_PAL_FE_000313D0[];
extern void func_011F40(void *fade);
extern void func_PAL_FE_0153C8(void);

void func_PAL_FE_015898(void)
{
    func_011F40(D_PAL_FE_000313D0);
    func_PAL_FE_0153C8();
}
