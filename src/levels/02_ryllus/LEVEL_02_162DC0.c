/* LEVEL_02:0x162DC0 -- placement copy of LEVEL_01_156EA0.c: when the status check fails, reports it and runs the follow-up with 1. */
extern char D_00233748[];
extern int func_0C2640(void);
extern void func_0BA548(char *msg, int code, unsigned int v);
extern void func_082F58(void *o, int a);

void func_162DC0(void *o)
{
    if (func_0C2640() == 0) {
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
            func_0BA548(D_00233748, -0x71, 0xFFFFFFFF);
            func_082F58(o, 1);
        } while (0);
    }
}

/* RAC5 role
 * Symbol: func_162DC0
 * Name: BoxBreakerHelp_Update
 * Kind: descriptive
 * Subsystem: User interface / Help messages
 * Confidence: high
 * Behavior: Per-frame update of the help object of the box breaker. As long
 *   as a pause screen is open it does nothing. Then it shows help message
 *   -0x71 with the voice line ht_boxbreaker, which appears only the first
 *   time, and shuts itself down.
 * Evidence: The class table names this callback BoxBreakerHelp::update, and
 *   D_00233748 holds the string ht_boxbreaker. func_0BA548 shows a message
 *   with its voice line once, func_0C2640 reads the number of the current
 *   pause screen, and func_082F58 ends an object.
 *   BoxBreakerHelp_Update__FP4Mobyf of Secret Agent Clank makes the same
 *   test and also ends the object.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x162DC0; 13 complete USA placements
 *   share this behavior
 */
