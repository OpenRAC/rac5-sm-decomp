/* RAC5 role
 * Symbol: func_0E8160
 * Name: UpdateScorePanel
 * Kind: descriptive
 * Subsystem: Multiplayer / Hint lines
 * Confidence: medium
 * Behavior: Runs only for a panel that is active and not finished. When its
 *   value rises above the best value so far and another side leads, it shows a
 *   hint to both players, with a different text for the player of that side,
 *   and records the new leader and value. When the value reaches the limit it
 *   announces the winner. The panel is marked finished when none of its four
 *   players has a slot left.
 * Evidence: func_092498 and func_092500 write the hint line of a player,
 *   func_0E2118 returns a text, func_0E7E60 stores the leading side and
 *   func_0E7D80 ends the round. LEVEL_16:0x115860 is the same code. The kind
 *   of match is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E8160; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E8160 */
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

/* Shows hint text id on one player's hint line after releasing the previous one. */
#define SHOW_HINT(index, previous, id) do { func_092498((index), (int)(previous), (id)); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 46 of 115 words differ */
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
                    SHOW_HINT(pl->slot - 1, D_00130998, 0x69E);
                } else {
                    fmt = func_0E2118(0x672);
                    sprintf(D_00202F48, fmt, func_0E7CC0(p->id));
                    func_092500(pl->slot - 1, D_00202F48, 0, 0x5A);
                }
            }
            func_0E7E60(p->id);
        }
        D_0011A9F4 = p->value;
    }
    if (D_0011AA08 && p->value >= D_0011AA08) {
        func_0E7E60(p->id);
        func_0E7D80(1, 0, 0x5A, 0);
    }
    for (j = 0; j < 4; j++) {
        if (p->child[j] && p->child[j]->slot)
            break;
    }
    if (j == 4)
        p->flags |= 4;
}
