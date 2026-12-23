/* RAC5 role
 * Symbol: func_0E9900
 * Name: CountPlayerKill
 * Kind: descriptive
 * Subsystem: Multiplayer / Score
 * Confidence: medium
 * Behavior: Counts a kill in the score tables. It raises the counter of the
 *   pair of players. For a kill of another player it raises the kills of the
 *   first player, in the mode with teams also those of the team, shows the
 *   message of the weapon with the names of both players, counts the weapon
 *   when it has levels, and shows the new number of kills. For a kill of
 *   oneself in the team mode the kills are lowered but not below zero, and the
 *   team loses one too. The last argument is not read.
 * Evidence: func_0E5970 gives the match mode, func_0E7D08 raises and
 *   func_0E7D30 lowers the counter of a team, func_0E8EC8 gives the name of a
 *   player, func_081AF8 formats a message and func_0F7380 shows the counter.
 *   D_0011AA40 is the list of 24 weapon keys. LEVEL_16:0x066138 passes 0 as
 *   the last argument. That mode 1 is a team mode is inferred.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E9900; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E9900 */
typedef struct {
    char pad_00[0xF8];
    int idx;
    int w0FC;
} Player;

extern int D_00203190[][4];
extern int D_002031E0[];
extern int D_00203268[];
extern int D_00203328[];
extern int D_0011AA40[];
extern int D_0011AAA0[];
extern int *D_0011AB00[];
extern unsigned char D_0011AB60[];

extern int func_0E5970(void);
extern void func_0E7D30(int a);
extern void func_0E7D08(int a);
extern void func_0F7380(int a, int b);
extern int *func_01EE10(int *a, int b);
extern char *func_0E8EC8(Player *p);
extern unsigned char *func_0E2118(int a);
extern int func_081AF8(int *a, int b, char *c, char *d, unsigned char *e);
extern void func_0EA740(int a);

static __inline__ int *MaxInt(int *a, int *b)
{
    if (*a < *b)
        return b;
    return a;
}

void func_0E9900(Player *a, Player *b, int key, int extra)
{
    int zero[4];
    int *p;
    int *q;
    int *r;
    unsigned int i;
    int v;

    D_00203190[a->idx][b->idx] = D_00203190[a->idx][b->idx] + 1;
    if (a != b) {
        D_002031E0[a->idx] = D_002031E0[a->idx] + 1;
        if (func_0E5970() == 1)
            func_0E7D08(a->w0FC);
        for (i = 0; i < 0x18; i++) {
            if (D_0011AA40[i] == key) {
                if (D_0011AB60[i] != 0) {
                    r = func_01EE10(D_0011AB00[i], a->idx);
                    v = r[4];
                } else {
                    v = D_0011AAA0[i];
                }
                func_081AF8(D_00203268, 0x6C7, func_0E8EC8(a), func_0E8EC8(b), func_0E2118(v));
                func_0EA740(0x5A);
                if (D_0011AB00[i] != 0)
                    goto inc;
                goto found;
            }
        }
    found:
        func_0F7380(D_002031E0[a->idx], 0x5A);
        return;
    inc:
        D_00203328[i] = D_00203328[i] + 1;
        goto found;
    } else {
        if (func_0E5970() == 1) {
            zero[0] = 0;
            D_002031E0[a->idx] = D_002031E0[a->idx] - 1;
            p = &D_002031E0[a->idx];
            q = MaxInt(zero, p);
            *p = *q;
            func_0E7D30(a->w0FC);
            func_0F7380(D_002031E0[a->idx], 0x5A);
        }
    }
}
