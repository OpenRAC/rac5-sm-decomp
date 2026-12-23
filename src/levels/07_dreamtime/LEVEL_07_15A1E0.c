/* LEVEL_07:0x15A1E0 -- placement copy of LEVEL_01_156EA0.c: when the status check fails, reports it and runs the follow-up with 1. */
extern char D_00232AE8[];
extern int func_0BDD90(void);
extern void func_0B5C98(char *msg, int code, unsigned int v);
extern void func_07E7F0(void *o, int a);

void func_15A1E0(void *o)
{
    if (func_0BDD90() == 0) {
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
            func_0B5C98(D_00232AE8, -0x71, 0xFFFFFFFF);
            func_07E7F0(o, 1);
        } while (0);
    }
}

/* RAC5 role
 * Symbol: func_15A1E0
 * Name: BoxBreakerHelp_Update
 * Kind: descriptive
 * Subsystem: User interface / Help messages
 * Confidence: high
 * Behavior: Per-frame update of the help object of the box breaker. As long
 *   as a pause screen is open it does nothing. Then it shows help message
 *   -0x71 with the voice line ht_boxbreaker, which appears only the first
 *   time, and shuts itself down.
 * Evidence: The class table names this callback BoxBreakerHelp::update, and
 *   D_00232AE8 holds the string ht_boxbreaker. func_0B5C98 shows a message
 *   with its voice line once, func_0BDD90 reads the number of the current
 *   pause screen, and func_07E7F0 ends an object.
 *   BoxBreakerHelp_Update__FP4Mobyf of Secret Agent Clank makes the same
 *   test and also ends the object.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x15A1E0; 13 complete USA placements
 *   share this behavior
 */
