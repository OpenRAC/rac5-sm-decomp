/* RAC5 role
 * Symbol: func_1172E0
 * Name: UpdateTeamTotals
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Increments one player's count. In mode 2, totals the counts of up to four
 *   players by team and sends both totals to the display for 75 frames.
 * Evidence: ScoreFlag calls this routine. The loop skips empty entries in D_002DFCF8 and
 *   uses each player's team as the index into the two sums passed to func_125680.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x118518
 */
typedef struct Obj {
    char pad[0xF8];
    int idx;
    int team;
} Obj;
extern int D_002DFCB8[4];
extern Obj *D_002DFCF8[4];
extern void *memset(void *, int, int);
extern int func_112E00(void);
extern void func_1153C0(int a);
extern void func_125680(int a, int b, int c);

void func_1172E0(Obj *o)
{
    int sums[2];
    unsigned int i;
    int *cnt;
    Obj **pp;

    D_002DFCB8[o->idx] += 1;
    if (func_112E00() == 2) {
        func_1153C0(o->team);
        memset(sums, 0, 8);
        cnt = D_002DFCB8;
        pp = D_002DFCF8;
        for (i = 0; i < 4; i++) {
            if (*pp != 0) {
                sums[(*pp)->team] += *cnt;
            }
            cnt++;
            pp++;
        }
        func_125680(sums[0], sums[1], 0x4B);
    }
}
