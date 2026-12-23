/* RAC5 role
 * Symbol: func_1156A8
 * Name: UpdateTwoSideMatchRules
 * Kind: descriptive
 * Subsystem: Multiplayer / Match rules
 * Confidence: high
 * Behavior: Per-frame update of the rules of a match between two sides.
 *   After the end was requested it counts down, stops the sounds and leaves
 *   the match. Then it runs the rule of the current mode for both sides, which
 *   can end the match early, and ends it with the winner or a draw when the
 *   time limit is reached.
 * Evidence: func_1135A8 returns the mode, func_1165A8 ends the match when
 *   one side is left, func_115CD8 stores the winner, func_115BB0 requests the
 *   end and func_116648 finds the best side and reports a draw. The
 *   multiplayer frame update at LEVEL_16:0x1134D0 calls it. The name of each
 *   mode is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1156A8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x1156A8 */
struct Obj;

typedef struct {
    int id;
    void *players[4];
    unsigned int flags;
    int val;
} Slot;

extern unsigned char D_001B94C8;
extern unsigned char D_001B94C9;
extern int D_001B94D0;
extern int D_001B94D4;
extern unsigned char D_001B94D8;
extern int D_001B94DC;
extern int D_001D16A0;
extern float D_001E07A0;
extern Slot D_002DFB38[2];
extern char D_001D0AD8[];

extern void SND_StopSoundsImmediate__Fb(int flag);
extern void func_0008E8(int a);
extern void func_0A4220(void);
extern void func_116780(int a0);
extern unsigned int func_1135A8(void);
extern int func_0A1790(int slot, int key);
extern int func_0A19F8(int slot, const void *voice, int key, unsigned int time);
extern int func_1165A8(void);
extern void func_115CD8(int value);
extern void func_115F70(struct Obj *o);
extern void func_115FD8(Slot *o);
extern void func_1161A8(Slot *o);
extern void func_116478(void);
extern void func_1164C0(void);
extern void func_116648(int *winner, char *draw);
extern int func_1167E8(void);
extern void func_115BB0(int a, int b, int c, int d);

static __inline__ void UpdateExit(void)
{
    if (D_001B94C8 == 0)
        return;
    D_001B94D4 -= 1;
    if (D_001B94D4 < 1) {
        if (D_001B94D8 == 0) {
            SND_StopSoundsImmediate__Fb(1);
            D_001B94D8 = 1;
        }
        if (D_001B94D4 < 0) {
            func_0008E8(0);
            func_0A4220();
            D_001B94C9 = 1;
            return;
        }
    }
    func_116780(D_001D16A0 != 0x10);
}

void func_1156A8(void)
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
    state = func_1135A8();
    switch (state) {
    case 0:
        for (i = 0; i < 2; i++) {
            if (func_0A1790(i, -0x32) == 0) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 32 of 217 words differ */
                    func_0A19F8(i, D_001D0AD8, -0x32, 0xFFFFFFFF);
                } while (0);
            }
        }
        if (func_1165A8() != 0)
            return;
        if (D_001B94DC != 0 && (float)D_001B94DC < D_001E07A0) {
            v = D_001B94D0;
            flag = v == -1;
            func_115CD8(v);
            func_115BB0(1, flag, 0x5A, 0);
            return;
        }
        p = D_002DFB38;
        for (n = 0; n < 2; n++) {
            if (D_001B94C8 != 0) {
                func_116478();
                break;
            }
            func_115F70((struct Obj *)p);
            p++;
        }
        break;
    case 1:
        if (func_1165A8() != 0)
            return;
        if (D_001B94DC != 0 && (float)D_001B94DC < D_001E07A0) {
            func_116648(&winner1, (char *)&draw1);
            func_115CD8(winner1);
            func_115BB0(1, draw1, 0x5A, 0);
            return;
        }
        p = D_002DFB38;
        for (n = 0; n < 2; n++) {
            if (D_001B94C8 != 0) {
                func_116478();
                break;
            }
            func_115FD8(p);
            p++;
        }
        if (D_001B94C8 == 0)
            func_1167E8();
        break;
    case 2:
        if (func_1165A8() != 0)
            return;
        if (D_001B94DC != 0 && (float)D_001B94DC < D_001E07A0) {
            func_116648(&winner2, (char *)&draw2);
            func_115CD8(winner2);
            func_115BB0(1, draw2, 0x5A, 0);
            return;
        }
        p = D_002DFB38;
        for (n = 0; n < 2; n++) {
            if (D_001B94C8 != 0) {
                func_116478();
                break;
            }
            func_1161A8(p);
            p++;
        }
        if (D_001B94C8 == 0)
            func_1167E8();
        break;
    }
    if (D_001B94DC != 0)
        func_1164C0();
}
