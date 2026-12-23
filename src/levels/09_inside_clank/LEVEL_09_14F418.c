/* LEVEL_09:0x14F418 -- placement copy of LEVEL_01_156EA0.c: when the status check fails, reports it and runs the follow-up with 1. */
extern char D_00207578[];
extern int func_0B8FE0(void);
extern void func_0B0EE8(char *msg, int code, unsigned int v);
extern void func_079108(void *o, int a);

void func_14F418(void *o)
{
    if (func_0B8FE0() == 0) {
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
            func_0B0EE8(D_00207578, -0x71, 0xFFFFFFFF);
            func_079108(o, 1);
        } while (0);
    }
}

/* RAC5 role
 * Symbol: func_14F418
 * Name: BoxBreakerHelp_Update
 * Kind: descriptive
 * Subsystem: User interface / Help messages
 * Confidence: high
 * Behavior: Per-frame update of the help object of the box breaker. As long
 *   as a pause screen is open it does nothing. Then it shows help message
 *   -0x71 with the voice line ht_boxbreaker, which appears only the first
 *   time, and shuts itself down.
 * Evidence: The class table names this callback BoxBreakerHelp::update, and
 *   D_00207578 holds the string ht_boxbreaker. func_0B0EE8 shows a message
 *   with its voice line once, func_0B8FE0 reads the number of the current
 *   pause screen, and func_079108 ends an object.
 *   BoxBreakerHelp_Update__FP4Mobyf of Secret Agent Clank makes the same
 *   test and also ends the object.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x14F418; 13 complete USA placements
 *   share this behavior
 */
