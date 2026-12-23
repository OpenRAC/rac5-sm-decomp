/* RAC5 role
 * Symbol: func_0D4230
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0D4208, which always returns 1, and
 *   without an action func_0D4210, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_00249B8C and, when its
 *   result is not 0, the one in D_00249B90. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0D4230; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0D4230 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_00249B90;
extern Condition D_00249B8C;
extern int func_0D4208(void);
extern void func_0D4210(void);
void func_0D4230(Condition condition, Action action)
{
    D_00249B8C = condition;
    D_00249B90 = action;
    if (condition == 0)
        D_00249B8C = func_0D4208;
    if (action == 0)
        D_00249B90 = func_0D4210;
}
