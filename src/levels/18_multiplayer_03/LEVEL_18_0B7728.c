/* RAC5 role
 * Symbol: func_0B7728
 * Name: SetConfirmCallbacks
 * Kind: descriptive
 * Subsystem: Frontend / State
 * Confidence: medium
 * Behavior: Stores a condition and an action for a later step of the menu.
 *   Without a condition it installs func_0B7700, which always returns 1, and
 *   without an action func_0B7708, which requests frontend state 4.
 * Evidence: LEVEL_01:0x0C9340 calls the function in D_001B01CC and, when its
 *   result is not 0, the one in D_001B01D0. LEVEL_01:0x0C93B0 restores both
 *   defaults by passing two zeros, and LEVEL_01:0x0C9680 passes a pair of its
 *   own. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0B7728; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0B7728 */
typedef int (*Condition)(void);
typedef void (*Action)(void);

extern Action D_001B01D0;
extern Condition D_001B01CC;
extern int func_0B7700(void);
extern void func_0B7708(void);
void func_0B7728(Condition condition, Action action)
{
    D_001B01CC = condition;
    D_001B01D0 = action;
    if (condition == 0)
        D_001B01CC = func_0B7700;
    if (action == 0)
        D_001B01D0 = func_0B7708;
}
