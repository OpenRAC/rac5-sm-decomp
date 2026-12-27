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

extern int D_0011A9F4;
extern int D_0011A9F8;
extern int D_0011AA08;
extern char D_00130998[];
extern char D_00202F48[];

extern unsigned char func_0E7DE0(void);
extern Player *func_0E5858(int index);
extern void func_092498(int index, int previous, int id);

/* LEVEL_20.REL:0x0E9338 */
#define SHOW_HINT(index, previous, id) do { func_092498((index), (int)(previous), (id)); } while (0) /* Shows hint text id on one player's hint line after releasing the previous one. */
extern char *func_0E2118(int key);
extern char *func_0E7CC0(int index);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_092500(int index, char *name, int flag, int value);
extern void func_0E7E60(int value);
extern void func_0E7D80(int a0, int a1, int a2, int a3);

void func_0E8160(Panel *p)
{
    unsigned int i;
    unsigned int j;
    Player *pl;
    char *fmt;

    if (!(p->flags & 2))
        return;
    if (p->flags & 4)
        return;
    if (func_0E7DE0() && D_0011A9F4 < p->value) {
        if (p->id != D_0011A9F8) {
            for (i = 0; i < 2; i++) {
                pl = func_0E5858(i);
                if (p->id == pl->id) {
                    SHOW_HINT(pl->slot - 1, D_00130998, 0x18DA);
                } else {
                    fmt = func_0E2118(0x18AE);
                    sprintf(D_00202F48, fmt, func_0E7CC0(p->id));
                    func_092500(pl->slot - 1, D_00202F48, 0, 0x4B);
                }
            }
            func_0E7E60(p->id);
        }
        D_0011A9F4 = p->value;
    }
    if (D_0011AA08 && p->value >= D_0011AA08) {
        func_0E7E60(p->id);
        func_0E7D80(1, 0, 0x4B, 0);
    }
    for (j = 0; j < 4; j++) {
        if (p->child[j] && p->child[j]->slot)
            break;
    }
    if (j == 4)
        p->flags |= 4;
}

/* RAC5 role
 * Symbol: func_0E8160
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
 *   records in mode 1. D_00130998 is mp60_taken_lead. func_0E7DE0 tells
 *   whether teams play, func_0E7E60 stores the leading side, func_0E7D80
 *   requests the end of the match, func_0E7CC0 gives a team name and
 *   func_092500 shows a text on a hint line. LEVEL_16:0x115A30 does the
 *   same for the teams of another mode. What the value counts is not
 *   established.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0E9338
 */
