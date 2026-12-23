/* RAC5 role
 * Symbol: func_0B8028
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0B8000, which always returns 1, and
 *   without an action func_0B8008, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_001AFECC and, when its
 *   result is not 0, the one in D_001AFED0. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0B8028; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0B8028 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_001AFED0;
extern Condition D_001AFECC;
extern int func_0B8000(void);
extern void func_0B8008(void);
void func_0B8028(Condition condition, Action action)
{
    D_001AFECC = condition;
    D_001AFED0 = action;
    if (condition == 0)
        D_001AFECC = func_0B8000;
    if (action == 0)
        D_001AFED0 = func_0B8008;
}
