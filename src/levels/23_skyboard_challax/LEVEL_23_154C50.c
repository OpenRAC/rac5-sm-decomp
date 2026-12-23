/* LEVEL_23:0x154C50 -- placement copy of LEVEL_01_156EA0.c: when the status check fails, reports it and runs the follow-up with 1. */
extern char D_001F18E0[];
extern int func_0B2AC8(void);
extern void func_0AAA18(char *msg, int code, unsigned int v);
extern void func_073A88(void *o, int a);

void func_154C50(void *o)
{
    if (func_0B2AC8() == 0) {
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
            func_0AAA18(D_001F18E0, -0x71, 0xFFFFFFFF);
            func_073A88(o, 1);
        } while (0);
    }
}

/* RAC5 role
 * Symbol: func_154C50
 * Name: BoxBreakerHelp_Update
 * Kind: descriptive
 * Subsystem: User interface / Help messages
 * Confidence: high
 * Behavior: Per-frame update of the help object of the box breaker. As long
 *   as a pause screen is open it does nothing. Then it shows help message
 *   -0x71 with the voice line ht_boxbreaker, which appears only the first
 *   time, and shuts itself down.
 * Evidence: The class table names this callback BoxBreakerHelp::update, and
 *   D_001F18E0 holds the string ht_boxbreaker. func_0AAA18 shows a message
 *   with its voice line once, func_0B2AC8 reads the number of the current
 *   pause screen, and func_073A88 ends an object.
 *   BoxBreakerHelp_Update__FP4Mobyf of Secret Agent Clank makes the same
 *   test and also ends the object.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x154C50; 13 complete USA placements
 *   share this behavior
 */
