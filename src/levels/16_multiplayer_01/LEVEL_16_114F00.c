/* RAC5 role
 * Symbol: func_114F00
 * Name: UpdateTwoSideMatchRules
 * Kind: descriptive
 * Subsystem: Multiplayer / Match rules
 * Confidence: high
 * Behavior: Per-frame update of the rules of a match between two sides.
 *   After the end was requested it counts down, stops the sounds and leaves
 *   the match. Then it runs the rule of the current mode for both sides, which
 *   can end the match early, and ends it with the winner or a draw when the
 *   time limit is reached.
 * Evidence: func_112E00 returns the mode, func_115E30 ends the match when
 *   one side is left, func_115560 stores the winner, func_115438 requests the
 *   end and func_115ED0 finds the best side and reports a draw. The
 *   multiplayer frame update at LEVEL_16:0x1134D0 calls it. The name of each
 *   mode is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x114F00; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x114F00 */
struct Obj;

typedef struct {
    int id;
    void *players[4];
    unsigned int flags;
    int val;
} Slot;

extern unsigned char D_001B8350;
extern unsigned char D_001B8351;
extern int D_001B8358;
extern int D_001B835C;
extern unsigned char D_001B8360;
extern int D_001B8364;
extern int D_001D04A0;
extern float D_001E0620;
extern Slot D_002DF9B8[2];
extern char D_001CF8D8[];

extern void SND_StopSoundsImmediate__Fb(int flag);
extern void func_0008E8(int a);
extern void func_0A49A8(void);
extern void func_116008(int a0);
extern unsigned int func_112E00(void);
extern int func_0A1F18(int slot, int key);
extern int func_0A2180(int slot, const void *voice, int key, unsigned int time);
extern int func_115E30(void);
extern void func_115560(int value);
extern void func_1157F8(struct Obj *o);
extern void func_115860(Slot *o);
extern void func_115A30(Slot *o);
extern void func_115D00(void);
extern void func_115D48(void);
extern void func_115ED0(int *winner, char *draw);
extern int func_116070(void);
extern void func_115438(int a, int b, int c, int d);

static __inline__ void UpdateExit(void)
{
    if (D_001B8350 == 0)
        return;
    D_001B835C -= 1;
    if (D_001B835C < 1) {
        if (D_001B8360 == 0) {
            SND_StopSoundsImmediate__Fb(1);
            D_001B8360 = 1;
        }
        if (D_001B835C < 0) {
            func_0008E8(0);
            func_0A49A8();
            D_001B8351 = 1;
            return;
        }
    }
    func_116008(D_001D04A0 != 0x10);
}

void func_114F00(void)
{
    int state;
    Slot *p;
    unsigned int n;
    unsigned int i;
    unsigned char draw1;
    unsigned char draw2;
    int winner1;
    int winner2;
    int v;
    int flag;

    UpdateExit();
    state = func_112E00();
    switch (state) {
    case 0:
        for (i = 0; i < 2; i++) {
            if (func_0A1F18(i, -0x32) == 0) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 32 of 217 words differ */
                    func_0A2180(i, D_001CF8D8, -0x32, 0xFFFFFFFF);
                } while (0);
            }
        }
        if (func_115E30() != 0)
            return;
        if (D_001B8364 != 0 && (float)D_001B8364 < D_001E0620) {
            v = D_001B8358;
            flag = v == -1;
            func_115560(v);
            func_115438(1, flag, 0x5A, 0);
            return;
        }
        p = D_002DF9B8;
        for (n = 0; n < 2; n++) {
            if (D_001B8350 != 0) {
                func_115D00();
                break;
            }
            func_1157F8((struct Obj *)p);
            p++;
        }
        break;
    case 1:
        if (func_115E30() != 0)
            return;
        if (D_001B8364 != 0 && (float)D_001B8364 < D_001E0620) {
            func_115ED0(&winner1, (char *)&draw1);
            func_115560(winner1);
            func_115438(1, draw1, 0x5A, 0);
            return;
        }
        p = D_002DF9B8;
        for (n = 0; n < 2; n++) {
            if (D_001B8350 != 0) {
                func_115D00();
                break;
            }
            func_115860(p);
            p++;
        }
        if (D_001B8350 == 0)
            func_116070();
        break;
    case 2:
        if (func_115E30() != 0)
            return;
        if (D_001B8364 != 0 && (float)D_001B8364 < D_001E0620) {
            func_115ED0(&winner2, (char *)&draw2);
            func_115560(winner2);
            func_115438(1, draw2, 0x5A, 0);
            return;
        }
        p = D_002DF9B8;
        for (n = 0; n < 2; n++) {
            if (D_001B8350 != 0) {
                func_115D00();
                break;
            }
            func_115A30(p);
            p++;
        }
        if (D_001B8350 == 0)
            func_116070();
        break;
    }
    if (D_001B8364 != 0)
        func_115D48();
}
