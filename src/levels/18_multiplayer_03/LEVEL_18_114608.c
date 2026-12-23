/* RAC5 role
 * Symbol: func_114608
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
 * Evidence: func_0A6F20 and func_0A6FA8 write the hint line of a player,
 *   func_10DFE0 returns a text, func_114308 stores the leading side and
 *   func_1141E0 ends the round. LEVEL_16:0x115860 is the same code. The kind
 *   of match is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x114608; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x114608 */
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

extern int D_001B97D4;
extern int D_001B97D8;
extern int D_001B97E8;
extern char D_001D0EA8[];
extern char D_002DFD70[];

extern unsigned char func_114240(void);
extern Player *func_111AA0(int index);
extern void func_0A6F20(int index, int previous, int id);

/* Shows hint text id on one player's hint line after releasing the previous one. */
#define SHOW_HINT(index, previous, id) do { func_0A6F20((index), (int)(previous), (id)); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 46 of 115 words differ */
extern char *func_10DFE0(int key);
extern char *func_1140F0(int index);
extern int sprintf(char *dst, const char *fmt, ...);
extern void func_0A6FA8(int index, char *name, int flag, int value);
extern void func_114308(int value);
extern void func_1141E0(int a0, int a1, int a2, int a3);

void func_114608(Panel *p)
{
    unsigned int i;
    unsigned int j;
    Player *pl;
    char *fmt;

    if (!(p->flags & 2))
        return;
    if (p->flags & 4)
        return;
    if (func_114240() && D_001B97D4 < p->value) {
        if (p->id != D_001B97D8) {
            for (i = 0; i < 2; i++) {
                pl = func_111AA0(i);
                if (p->id == pl->id) {
                    SHOW_HINT(pl->slot - 1, D_001D0EA8, 0x69E);
                } else {
                    fmt = func_10DFE0(0x672);
                    sprintf(D_002DFD70, fmt, func_1140F0(p->id));
                    func_0A6FA8(pl->slot - 1, D_002DFD70, 0, 0x5A);
                }
            }
            func_114308(p->id);
        }
        D_001B97D4 = p->value;
    }
    if (D_001B97E8 && p->value >= D_001B97E8) {
        func_114308(p->id);
        func_1141E0(1, 0, 0x5A, 0);
    }
    for (j = 0; j < 4; j++) {
        if (p->child[j] && p->child[j]->slot)
            break;
    }
    if (j == 4)
        p->flags |= 4;
}
