/* RAC5 role
 * Symbol: func_114D50
 * Name: AnnounceDomination
 * Kind: descriptive
 * Subsystem: Multiplayer / Lead announcement
 * Confidence: medium
 * Behavior: Announces that the given side dominates the match, unless the
 *   same side was announced before, or func_1125C8 is nonzero and the side is
 *   not 0. When func_114BF8 is zero it writes text 0x675 with the name of the
 *   leading player for both views; in mode 1 it writes the same text with the
 *   side's name; otherwise it plays the blue or red on-fire sound and shows
 *   text 0x671 or 0x670 for both views. Then it stores the side and sets the
 *   already-announced byte.
 * Evidence: The accepted caller at LEVEL_17:0x1157D0 calls it when one side
 *   has more than double the count of the other. D_001C2D78 and D_001C2D90
 *   hold the names mp09_blue_on_fire and mp08_red_on_fire, func_10E8A8 returns
 *   a localized text and func_0A7510 shows it. The meaning of func_1125C8 is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x114D50; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x114D50 */
extern unsigned char D_001AB96E;
extern int D_001AB970;
extern char D_001C2D70[];
extern char D_001C2D78[];
extern char D_001C2D90[];
extern char D_002D0CF0[];

extern int sprintf(char *buffer, const char *format, ...);
extern void func_0A7488(int index, int sound, int id);
extern void func_0A7510(int index, char *text, int flag, int duration);
extern void func_0A75D8(void *text, void *flag, void *duration);
extern char *func_10E8A8(int id);
extern unsigned int func_112590(void);
extern unsigned int func_1125C8(void);
extern char *func_114AB0(int index);
extern unsigned char func_114BF8(void);
extern int func_115940(int index);
extern void *func_115D28(void *player);

#define ANNOUNCE(view, sound, id) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 4 bytes shorter */ \
        func_0A7488(view, (int)(sound), id); \
    } while (0)

static __inline__ char *LeaderName(int side)
{
    int player = func_115940(side);

    if (player != 0)
        return func_115D28((void *)player);
    return 0;
}

void func_114D50(int side)
{
    int i;

    if (D_001AB96E != 0 && side == D_001AB970)
        return;
    if (func_1125C8() != 0 && side != 0)
        return;
    if (func_114BF8() == 0) {
        char *name = LeaderName(side);

        sprintf(D_002D0CF0, func_10E8A8(0x675), name != 0 ? name : D_001C2D70);
        for (i = 0; i < 2; i++)
            func_0A7510(i, D_002D0CF0, 0, 90);
    } else if (func_112590() == 1) {
        sprintf(D_002D0CF0, func_10E8A8(0x675), func_114AB0(side));
        func_0A75D8(D_002D0CF0, 0, (void *)90);
    } else {
        for (i = 0; i < 2; i++) {
            if (side != 0)
                ANNOUNCE(i, D_001C2D78, 0x671);
            else
                ANNOUNCE(i, D_001C2D90, 0x670);
        }
    }
    D_001AB970 = side;
    D_001AB96E = 1;
}
