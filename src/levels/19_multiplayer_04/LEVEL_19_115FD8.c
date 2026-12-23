/* RAC5 role
 * Symbol: func_115FD8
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
 * Evidence: func_0A7820 and func_0A78A8 write the hint line of a player,
 *   func_10F9D0 returns a text, func_115CD8 stores the leading side and
 *   func_115BB0 ends the round. LEVEL_16:0x115860 is the same code. The kind
 *   of match is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x115FD8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x115FD8 */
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

/* Shows hint text id on one player's hint line after releasing the previous one. */
#define SHOW_HINT(index, previous, id) do { func_0A7820((index), (int)(previous), (id)); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 46 of 115 words differ */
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
                    SHOW_HINT(pl->slot - 1, D_001D0B28, 0x69E);
                } else {
                    fmt = func_10F9D0(0x672);
                    sprintf(D_002DFB70, fmt, func_115AC8(p->id));
                    func_0A78A8(pl->slot - 1, D_002DFB70, 0, 0x5A);
                }
            }
            func_115CD8(p->id);
        }
        D_001B94CC = p->value;
    }
    if (D_001B94E0 && p->value >= D_001B94E0) {
        func_115CD8(p->id);
        func_115BB0(1, 0, 0x5A, 0);
    }
    for (j = 0; j < 4; j++) {
        if (p->child[j] && p->child[j]->slot)
            break;
    }
    if (j == 4)
        p->flags |= 4;
}
