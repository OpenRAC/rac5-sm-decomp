/* RAC5 role
 * Symbol: func_115D68
 * Name: AnnounceDomination
 * Kind: descriptive
 * Subsystem: Multiplayer / Lead announcement
 * Confidence: medium
 * Behavior: Announces that the given side dominates the match, unless the
 *   same side was announced before, or func_1135E0 is nonzero and the side is
 *   not 0. When func_115C10 is zero it writes text 0x675 with the name of the
 *   leading player for both views; in mode 1 it writes the same text with the
 *   side's name; otherwise it plays the blue or red on-fire sound and shows
 *   text 0x671 or 0x670 for both views. Then it stores the side and sets the
 *   already-announced byte.
 * Evidence: The accepted caller at LEVEL_17:0x1157D0 calls it when one side
 *   has more than double the count of the other. D_001D0AF8 and D_001D0B10
 *   hold the names mp09_blue_on_fire and mp08_red_on_fire, func_10F9D0 returns
 *   a localized text and func_0A78A8 shows it. The meaning of func_1135E0 is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x115D68; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x115D68 */
extern unsigned char D_001B94EE;
extern int D_001B94F0;
extern char D_001D0AF0[];
extern char D_001D0AF8[];
extern char D_001D0B10[];
extern char D_002DFB70[];

extern int sprintf(char *buffer, const char *format, ...);
extern void func_0A7820(int index, int sound, int id);
extern void func_0A78A8(int index, char *text, int flag, int duration);
extern void func_0A7970(void *text, void *flag, void *duration);
extern char *func_10F9D0(int id);
extern unsigned int func_1135A8(void);
extern unsigned int func_1135E0(void);
extern char *func_115AC8(int index);
extern unsigned char func_115C10(void);
extern int func_116958(int index);
extern void *func_116D40(void *player);

#define ANNOUNCE(view, sound, id) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 4 bytes shorter */ \
        func_0A7820(view, (int)(sound), id); \
    } while (0)

static __inline__ char *LeaderName(int side)
{
    int player = func_116958(side);

    if (player != 0)
        return func_116D40((void *)player);
    return 0;
}

void func_115D68(int side)
{
    int i;

    if (D_001B94EE != 0 && side == D_001B94F0)
        return;
    if (func_1135E0() != 0 && side != 0)
        return;
    if (func_115C10() == 0) {
        char *name = LeaderName(side);

        sprintf(D_002DFB70, func_10F9D0(0x675), name != 0 ? name : D_001D0AF0);
        for (i = 0; i < 2; i++)
            func_0A78A8(i, D_002DFB70, 0, 90);
    } else if (func_1135A8() == 1) {
        sprintf(D_002DFB70, func_10F9D0(0x675), func_115AC8(side));
        func_0A7970(D_002DFB70, 0, (void *)90);
    } else {
        for (i = 0; i < 2; i++) {
            if (side != 0)
                ANNOUNCE(i, D_001D0AF8, 0x671);
            else
                ANNOUNCE(i, D_001D0B10, 0x670);
        }
    }
    D_001B94F0 = side;
    D_001B94EE = 1;
}
