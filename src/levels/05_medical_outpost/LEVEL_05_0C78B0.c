/* RAC5 role
 * Symbol: func_0C78B0
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0C7888, which always returns 1, and
 *   without an action func_0C7890, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_001F004C and, when its
 *   result is not 0, the one in D_001F0050. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0C78B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0C78B0 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_001F0050;
extern Condition D_001F004C;
extern int func_0C7888(void);
extern void func_0C7890(void);
void func_0C78B0(Condition condition, Action action)
{
    D_001F004C = condition;
    D_001F0050 = action;
    if (condition == 0)
        D_001F004C = func_0C7888;
    if (action == 0)
        D_001F0050 = func_0C7890;
}
