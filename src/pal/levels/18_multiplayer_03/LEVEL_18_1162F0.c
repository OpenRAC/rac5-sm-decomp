/* RAC5 role
 * Symbol: func_1162F0
 * Name: UpdateTeamTotals
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Increments one player's count. In mode 2, totals the counts of up to four
 *   players by team and sends both totals to the display for 75 frames.
 * Evidence: ScoreFlag calls this routine. The loop skips empty entries in D_002E0078 and
 *   uses each player's team as the index into the two sums passed to func_124738.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x117528
 */
typedef struct Obj {
    char pad[0xF8];
    int idx;
    int team;
} Obj;
extern int D_002E0038[4];
extern Obj *D_002E0078[4];
extern void *memset(void *, int, int);
extern int func_111BB8(void);
extern void func_114160(int a);
extern void func_124738(int a, int b, int c);

void func_1162F0(Obj *o)
{
    int sums[2];
    unsigned int i;
    int *cnt;
    Obj **pp;

    D_002E0038[o->idx] += 1;
    if (func_111BB8() == 2) {
        func_114160(o->team);
        memset(sums, 0, 8);
        cnt = D_002E0038;
        pp = D_002E0078;
        for (i = 0; i < 4; i++) {
            if (*pp != 0) {
                sums[(*pp)->team] += *cnt;
            }
            cnt++;
            pp++;
        }
        func_124738(sums[0], sums[1], 0x4B);
    }
}
