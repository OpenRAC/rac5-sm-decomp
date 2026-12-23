/* RAC5 role
 * Symbol: func_0E7EF0
 * Name: AnnounceDomination
 * Kind: descriptive
 * Subsystem: Multiplayer / Lead announcement
 * Confidence: medium
 * Behavior: Announces that the given side dominates the match, unless the
 *   same side was announced before, or func_0E59A8 is nonzero and the side is
 *   not 0. When func_0E7DE0 is zero it writes text 0x675 with the name of the
 *   leading player for both views; in mode 1 it writes the same text with the
 *   side's name; otherwise it plays the blue or red on-fire sound and shows
 *   text 0x671 or 0x670 for both views. Then it stores the side and sets the
 *   already-announced byte.
 * Evidence: The accepted caller at LEVEL_17:0x1157D0 calls it when one side
 *   has more than double the count of the other. D_00130968 and D_00130980
 *   hold the names mp09_blue_on_fire and mp08_red_on_fire, func_0E2118 returns
 *   a localized text and func_092500 shows it. The meaning of func_0E59A8 is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E7EF0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E7EF0 */
extern unsigned char D_0011AA16;
extern int D_0011AA18;
extern char D_00130960[];
extern char D_00130968[];
extern char D_00130980[];
extern char D_00202F48[];

extern int sprintf(char *buffer, const char *format, ...);
extern void func_092498(int index, int sound, int id);
extern void func_092500(int index, char *text, int flag, int duration);
extern void func_0925C8(void *text, void *flag, void *duration);
extern char *func_0E2118(int id);
extern unsigned int func_0E5970(void);
extern unsigned int func_0E59A8(void);
extern char *func_0E7CC0(int index);
extern unsigned char func_0E7DE0(void);
extern int func_0E8AE0(int index);
extern void *func_0E8EC8(void *player);

#define ANNOUNCE(view, sound, id) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 4 bytes shorter */ \
        func_092498(view, (int)(sound), id); \
    } while (0)

static __inline__ char *LeaderName(int side)
{
    int player = func_0E8AE0(side);

    if (player != 0)
        return func_0E8EC8((void *)player);
    return 0;
}

void func_0E7EF0(int side)
{
    int i;

    if (D_0011AA16 != 0 && side == D_0011AA18)
        return;
    if (func_0E59A8() != 0 && side != 0)
        return;
    if (func_0E7DE0() == 0) {
        char *name = LeaderName(side);

        sprintf(D_00202F48, func_0E2118(0x675), name != 0 ? name : D_00130960);
        for (i = 0; i < 2; i++)
            func_092500(i, D_00202F48, 0, 90);
    } else if (func_0E5970() == 1) {
        sprintf(D_00202F48, func_0E2118(0x675), func_0E7CC0(side));
        func_0925C8(D_00202F48, 0, (void *)90);
    } else {
        for (i = 0; i < 2; i++) {
            if (side != 0)
                ANNOUNCE(i, D_00130968, 0x671);
            else
                ANNOUNCE(i, D_00130980, 0x670);
        }
    }
    D_0011AA18 = side;
    D_0011AA16 = 1;
}
