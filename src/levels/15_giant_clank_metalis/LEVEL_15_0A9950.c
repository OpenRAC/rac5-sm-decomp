/* RAC5 role
 * Symbol: func_0A9950
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0A9928, which always returns 1, and
 *   without an action func_0A9930, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_0015594C and, when its
 *   result is not 0, the one in D_00155950. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0A9950, LEVEL_21.REL + 0x0A9950; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0A9950 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_00155950;
extern Condition D_0015594C;
extern int func_0A9928(void);
extern void func_0A9930(void);
void func_0A9950(Condition condition, Action action)
{
    D_0015594C = condition;
    D_00155950 = action;
    if (condition == 0)
        D_0015594C = func_0A9928;
    if (action == 0)
        D_00155950 = func_0A9930;
}
