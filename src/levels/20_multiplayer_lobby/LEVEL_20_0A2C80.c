/* RAC5 role
 * Symbol: func_0A2C80
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0A2C58, which always returns 1, and
 *   without an action func_0A2C60, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_0011142C and, when its
 *   result is not 0, the one in D_00111430. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A2C80; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A2C80 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_00111430;
extern Condition D_0011142C;
extern int func_0A2C58(void);
extern void func_0A2C60(void);
void func_0A2C80(Condition condition, Action action)
{
    D_0011142C = condition;
    D_00111430 = action;
    if (condition == 0)
        D_0011142C = func_0A2C58;
    if (action == 0)
        D_00111430 = func_0A2C60;
}
