/* RAC5 role
 * Symbol: func_0C9308
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0C92E0, which always returns 1, and
 *   without an action func_0C92E8, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_00200CCC and, when its
 *   result is not 0, the one in D_00200CD0. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0C9308; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0C9308 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_00200CD0;
extern Condition D_00200CCC;
extern int func_0C92E0(void);
extern void func_0C92E8(void);
void func_0C9308(Condition condition, Action action)
{
    D_00200CCC = condition;
    D_00200CD0 = action;
    if (condition == 0)
        D_00200CCC = func_0C92E0;
    if (action == 0)
        D_00200CD0 = func_0C92E8;
}
