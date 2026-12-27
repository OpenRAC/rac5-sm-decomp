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

extern int D_001B94CC;
extern int D_001B94D0;
extern int D_001B94E0;
extern char D_001D0B28[];
extern char D_002DFB70[];

extern unsigned char func_115C10(void);
extern Player *func_113490(int index);
extern void func_0A7820(int index, int previous, int id);

/* LEVEL_19.REL:0x117210 */
#define SHOW_HINT(index, previous, id) do { func_0A7820((index), (int)(previous), (id)); } while (0) /* Shows hint text id on one player's hint line after releasing the previous one. */
extern char *func_10F9D0(int key);
extern char *func_115AC8(int index);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_0A78A8(int index, char *name, int flag, int value);
extern void func_115CD8(int value);
extern void func_115BB0(int a0, int a1, int a2, int a3);

void func_115FD8(Panel *p)
{
    unsigned int i;
    unsigned int j;
    Player *pl;
    char *fmt;

    if (!(p->flags & 2))
        return;
    if (p->flags & 4)
        return;
    if (func_115C10() && D_001B94CC < p->value) {
        if (p->id != D_001B94D0) {
            for (i = 0; i < 2; i++) {
                pl = func_113490(i);
                if (p->id == pl->id) {
                    SHOW_HINT(pl->slot - 1, D_001D0B28, 0x18DA);
                } else {
                    fmt = func_10F9D0(0x18AE);
                    sprintf(D_002DFB70, fmt, func_115AC8(p->id));
                    func_0A78A8(pl->slot - 1, D_002DFB70, 0, 0x4B);
                }
            }
            func_115CD8(p->id);
        }
        D_001B94CC = p->value;
    }
    if (D_001B94E0 && p->value >= D_001B94E0) {
        func_115CD8(p->id);
        func_115BB0(1, 0, 0x4B, 0);
    }
    for (j = 0; j < 4; j++) {
        if (p->child[j] && p->child[j]->slot)
            break;
    }
    if (j == 4)
        p->flags |= 4;
}

/* RAC5 role
 * Symbol: func_115FD8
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
 *   records in mode 1. D_001D0B28 is mp60_taken_lead. func_115C10 tells
 *   whether teams play, func_115CD8 stores the leading side, func_115BB0
 *   requests the end of the match, func_115AC8 gives a team name and
 *   func_0A78A8 shows a text on a hint line. LEVEL_16:0x115A30 does the
 *   same for the teams of another mode. What the value counts is not
 *   established.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x117210
 */
