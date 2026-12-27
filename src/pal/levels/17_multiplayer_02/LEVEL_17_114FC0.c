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

extern int D_001AB94C;
extern int D_001AB950;
extern int D_001AB960;
extern char D_001C2DA8[];
extern char D_002D0CF0[];

extern unsigned char func_114BF8(void);
extern Player *func_112478(int index);
extern void func_0A7488(int index, int previous, int id);

/* LEVEL_17.REL:0x1161F8 */
#define SHOW_HINT(index, previous, id) do { func_0A7488((index), (int)(previous), (id)); } while (0) /* Shows hint text id on one player's hint line after releasing the previous one. */
extern char *func_10E8A8(int key);
extern char *func_114AB0(int index);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_0A7510(int index, char *name, int flag, int value);
extern void func_114CC0(int value);
extern void func_114B98(int a0, int a1, int a2, int a3);

void func_114FC0(Panel *p)
{
    unsigned int i;
    unsigned int j;
    Player *pl;
    char *fmt;

    if (!(p->flags & 2))
        return;
    if (p->flags & 4)
        return;
    if (func_114BF8() && D_001AB94C < p->value) {
        if (p->id != D_001AB950) {
            for (i = 0; i < 2; i++) {
                pl = func_112478(i);
                if (p->id == pl->id) {
                    SHOW_HINT(pl->slot - 1, D_001C2DA8, 0x18DA);
                } else {
                    fmt = func_10E8A8(0x18AE);
                    sprintf(D_002D0CF0, fmt, func_114AB0(p->id));
                    func_0A7510(pl->slot - 1, D_002D0CF0, 0, 0x4B);
                }
            }
            func_114CC0(p->id);
        }
        D_001AB94C = p->value;
    }
    if (D_001AB960 && p->value >= D_001AB960) {
        func_114CC0(p->id);
        func_114B98(1, 0, 0x4B, 0);
    }
    for (j = 0; j < 4; j++) {
        if (p->child[j] && p->child[j]->slot)
            break;
    }
    if (j == 4)
        p->flags |= 4;
}

/* RAC5 role
 * Symbol: func_114FC0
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
 *   records in mode 1. D_001C2DA8 is mp60_taken_lead. func_114BF8 tells
 *   whether teams play, func_114CC0 stores the leading side, func_114B98
 *   requests the end of the match, func_114AB0 gives a team name and
 *   func_0A7510 shows a text on a hint line. LEVEL_16:0x115A30 does the
 *   same for the teams of another mode. What the value counts is not
 *   established.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x1161F8
 */
