/* LEVEL_05:0x151E28 -- placement copy of LEVEL_01_156EA0.c: when the status check fails, reports it and runs the follow-up with 1. */
extern char D_0020C838[];
extern int func_0BA2D8(void);
extern void func_0B21F8(char *msg, int code, unsigned int v);
extern void func_079CF8(void *o, int a);

void func_151E28(void *o)
{
    if (func_0BA2D8() == 0) {
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
            func_0B21F8(D_0020C838, -0x71, 0xFFFFFFFF);
            func_079CF8(o, 1);
        } while (0);
    }
}

/* RAC5 role
 * Symbol: func_151E28
 * Name: BoxBreakerHelp_Update
 * Kind: descriptive
 * Subsystem: User interface / Help messages
 * Confidence: high
 * Behavior: Per-frame update of the help object of the box breaker. As long
 *   as a pause screen is open it does nothing. Then it shows help message
 *   -0x71 with the voice line ht_boxbreaker, which appears only the first
 *   time, and shuts itself down.
 * Evidence: The class table names this callback BoxBreakerHelp::update, and
 *   D_0020C838 holds the string ht_boxbreaker. func_0B21F8 shows a message
 *   with its voice line once, func_0BA2D8 reads the number of the current
 *   pause screen, and func_079CF8 ends an object.
 *   BoxBreakerHelp_Update__FP4Mobyf of Secret Agent Clank makes the same
 *   test and also ends the object.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x151E28; 13 complete USA placements
 *   share this behavior
 */
