/* RAC5 role
 * Symbol: func_0E78A0
 * Name: UpdateTwoSideMatchRules
 * Kind: descriptive
 * Subsystem: Multiplayer / Match rules
 * Confidence: high
 * Behavior: Per-frame update of the rules of a match between two sides.
 *   After the end was requested it counts down, stops the sounds and leaves
 *   the match. Then it runs the rule of the current mode for both sides, which
 *   can end the match early, and ends it with the winner or a draw when the
 *   time limit is reached.
 * Evidence: func_0E5970 returns the mode, func_0E8730 ends the match when
 *   one side is left, func_0E7E60 stores the winner, func_0E7D80 requests the
 *   end and func_0E87D0 finds the best side and reports a draw. The
 *   multiplayer frame update at LEVEL_16:0x1134D0 calls it. The name of each
 *   mode is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E78A0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E78A0 */
struct Obj;

typedef struct {
    int id;
    void *players[4];
    unsigned int flags;
    int val;
} Slot;

extern unsigned char D_0011A9F0;
extern unsigned char D_0011A9F1;
extern int D_0011A9F8;
extern int D_0011A9FC;
extern unsigned char D_0011AA00;
extern int D_0011AA04;
extern int D_00131510;
extern float D_00137FA0;
extern Slot D_00202F10[2];
extern char D_00130948[];

extern void SND_StopSoundsImmediate__Fb(int flag);
extern void func_0008D0(int a);
extern void func_08F020(void);
extern void func_0E8908(int a0);
extern unsigned int func_0E5970(void);
extern int func_08C5F8(int slot, int key);
extern int func_08C860(int slot, const void *voice, int key, unsigned int time);
extern int func_0E8730(void);
extern void func_0E7E60(int value);
extern void func_0E80F8(struct Obj *o);
extern void func_0E8160(Slot *o);
extern void func_0E8330(Slot *o);
extern void func_0E8600(void);
extern void func_0E8648(void);
extern void func_0E87D0(int *winner, char *draw);
extern int func_0E8970(void);
extern void func_0E7D80(int a, int b, int c, int d);

static __inline__ void UpdateExit(void)
{
    if (D_0011A9F0 == 0)
        return;
    D_0011A9FC -= 1;
    if (D_0011A9FC < 1) {
        if (D_0011AA00 == 0) {
            SND_StopSoundsImmediate__Fb(1);
            D_0011AA00 = 1;
        }
        if (D_0011A9FC < 0) {
            func_0008D0(0);
            func_08F020();
            D_0011A9F1 = 1;
            return;
        }
    }
    func_0E8908(D_00131510 != 0x10);
}

void func_0E78A0(void)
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
    state = func_0E5970();
    switch (state) {
    case 0:
        for (i = 0; i < 2; i++) {
            if (func_08C5F8(i, -0x32) == 0) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 32 of 217 words differ */
                    func_08C860(i, D_00130948, -0x32, 0xFFFFFFFF);
                } while (0);
            }
        }
        if (func_0E8730() != 0)
            return;
        if (D_0011AA04 != 0 && (float)D_0011AA04 < D_00137FA0) {
            v = D_0011A9F8;
            flag = v == -1;
            func_0E7E60(v);
            func_0E7D80(1, flag, 0x5A, 0);
            return;
        }
        p = D_00202F10;
        for (n = 0; n < 2; n++) {
            if (D_0011A9F0 != 0) {
                func_0E8600();
                break;
            }
            func_0E80F8((struct Obj *)p);
            p++;
        }
        break;
    case 1:
        if (func_0E8730() != 0)
            return;
        if (D_0011AA04 != 0 && (float)D_0011AA04 < D_00137FA0) {
            func_0E87D0(&winner1, (char *)&draw1);
            func_0E7E60(winner1);
            func_0E7D80(1, draw1, 0x5A, 0);
            return;
        }
        p = D_00202F10;
        for (n = 0; n < 2; n++) {
            if (D_0011A9F0 != 0) {
                func_0E8600();
                break;
            }
            func_0E8160(p);
            p++;
        }
        if (D_0011A9F0 == 0)
            func_0E8970();
        break;
    case 2:
        if (func_0E8730() != 0)
            return;
        if (D_0011AA04 != 0 && (float)D_0011AA04 < D_00137FA0) {
            func_0E87D0(&winner2, (char *)&draw2);
            func_0E7E60(winner2);
            func_0E7D80(1, draw2, 0x5A, 0);
            return;
        }
        p = D_00202F10;
        for (n = 0; n < 2; n++) {
            if (D_0011A9F0 != 0) {
                func_0E8600();
                break;
            }
            func_0E8330(p);
            p++;
        }
        if (D_0011A9F0 == 0)
            func_0E8970();
        break;
    }
    if (D_0011AA04 != 0)
        func_0E8648();
}
