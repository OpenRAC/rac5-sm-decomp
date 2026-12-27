/* RAC5 role
 * Symbol: func_117C90
 * Name: UpdateTeamTotals
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Increments one player's count. In mode 2, totals the counts of up to four
 *   players by team and sends both totals to the display for 75 frames.
 * Evidence: ScoreFlag calls this routine. The loop skips empty entries in D_002DFE78 and
 *   uses each player's team as the index into the two sums passed to func_125FE8.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x118EC8
 */
typedef struct Obj {
    char pad[0xF8];
    int idx;
    int team;
} Obj;
extern int D_002DFE38[4];
extern Obj *D_002DFE78[4];
extern void *memset(void *, int, int);
extern int func_1135A8(void);
extern void func_115B38(int a);
extern void func_125FE8(int a, int b, int c);

void func_117C90(Obj *o)
{
    int sums[2];
    unsigned int i;
    int *cnt;
    Obj **pp;

    D_002DFE38[o->idx] += 1;
    if (func_1135A8() == 2) {
        func_115B38(o->team);
        memset(sums, 0, 8);
        cnt = D_002DFE38;
        pp = D_002DFE78;
        for (i = 0; i < 4; i++) {
            if (*pp != 0) {
                sums[(*pp)->team] += *cnt;
            }
            cnt++;
            pp++;
        }
        func_125FE8(sums[0], sums[1], 0x4B);
    }
}
