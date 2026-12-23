/* LEVEL_16:0x115860 -- updates the hint lines and the focus state of a menu panel when its value changes */
typedef struct Player {
    char pad0[0xF4];
    int slot;
    int padF8;
    int id;
} Player;

typedef struct Panel {
    int id;
    Player *child[4];
    int flags;
    int value;
} Panel;

extern int D_001B8354;
extern int D_001B8358;
extern int D_001B8368;
extern char D_001CF928[];
extern char D_002DF9F0[];

extern unsigned char func_115498(void);
extern Player *func_112CE8(int index);
extern void func_0A7F48(int index, int previous, int id);

/* Shows hint text id on one player's hint line after releasing the previous one. */
#define SHOW_HINT(index, previous, id) do { func_0A7F48((index), (int)(previous), (id)); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 46 of 115 words differ */
extern char *func_10F330(int key);
extern char *func_115350(int index);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_0A7FD0(int index, char *name, int flag, int value);
extern void func_115560(int value);
extern void func_115438(int a0, int a1, int a2, int a3);

void func_115860(Panel *p)
{
    unsigned int i;
    unsigned int j;
    Player *pl;
    char *fmt;

    if (!(p->flags & 2))
        return;
    if (p->flags & 4)
        return;
    if (func_115498() && D_001B8354 < p->value) {
        if (p->id != D_001B8358) {
            for (i = 0; i < 2; i++) {
                pl = func_112CE8(i);
                if (p->id == pl->id) {
                    SHOW_HINT(pl->slot - 1, D_001CF928, 0x69E);
                } else {
                    fmt = func_10F330(0x672);
                    sprintf(D_002DF9F0, fmt, func_115350(p->id));
                    func_0A7FD0(pl->slot - 1, D_002DF9F0, 0, 0x5A);
                }
            }
            func_115560(p->id);
        }
        D_001B8354 = p->value;
    }
    if (D_001B8368 && p->value >= D_001B8368) {
        func_115560(p->id);
        func_115438(1, 0, 0x5A, 0);
    }
    for (j = 0; j < 4; j++) {
        if (p->child[j] && p->child[j]->slot)
            break;
    }
    if (j == 4)
        p->flags |= 4;
}

/* RAC5 role
 * Symbol: func_115860
 * Name: UpdateScorePanel
 * Kind: descriptive
 * Subsystem: Multiplayer / Hint lines
 * Confidence: high
 * Behavior: Checks one side of a match in mode 1. In a team match, when its
 *   value rises above the best value so far and another side leads, the
 *   players of this side hear and read that they have taken the lead, the
 *   others read the name of the new leading team, and the leader and the
 *   value are stored. When a score limit is set and reached, this side
 *   becomes the winner and the match ends. A side without any player
 *   present is marked as finished.
 * Evidence: The match rules at LEVEL_16:0x114F00 call it for both side
 *   records in mode 1. D_001CF928 is mp60_taken_lead. func_115498 tells
 *   whether teams play, func_115560 stores the leading side, func_115438
 *   requests the end of the match, func_115350 gives a team name and
 *   func_0A7FD0 shows a text on a hint line. LEVEL_16:0x115A30 does the
 *   same for the teams of another mode. What the value counts is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x115860; 5 complete USA placements
 *   share this behavior
 */
