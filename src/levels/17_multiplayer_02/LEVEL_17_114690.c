/* RAC5 role
 * Symbol: func_114690
 * Name: UpdateTwoSideMatchRules
 * Kind: descriptive
 * Subsystem: Multiplayer / Match rules
 * Confidence: high
 * Behavior: Per-frame update of the rules of a match between two sides.
 *   After the end was requested it counts down, stops the sounds and leaves
 *   the match. Then it runs the rule of the current mode for both sides, which
 *   can end the match early, and ends it with the winner or a draw when the
 *   time limit is reached.
 * Evidence: func_112590 returns the mode, func_115590 ends the match when
 *   one side is left, func_114CC0 stores the winner, func_114B98 requests the
 *   end and func_115630 finds the best side and reports a draw. The
 *   multiplayer frame update at LEVEL_16:0x1134D0 calls it. The name of each
 *   mode is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x114690; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x114690 */
struct Obj;

typedef struct {
    int id;
    void *players[4];
    unsigned int flags;
    int val;
} Slot;

extern unsigned char D_001AB948;
extern unsigned char D_001AB949;
extern int D_001AB950;
extern int D_001AB954;
extern unsigned char D_001AB958;
extern int D_001AB95C;
extern int D_001C3920;
extern float D_001D1920;
extern Slot D_002D0CB8[2];
extern char D_001C2D58[];

extern void SND_StopSoundsImmediate__Fb(int flag);
extern void func_0008E8(int a);
extern void func_0A3E88(void);
extern void func_115768(int a0);
extern unsigned int func_112590(void);
extern int func_0A13F8(int slot, int key);
extern int func_0A1660(int slot, const void *voice, int key, unsigned int time);
extern int func_115590(void);
extern void func_114CC0(int value);
extern void func_114F58(struct Obj *o);
extern void func_114FC0(Slot *o);
extern void func_115190(Slot *o);
extern void func_115460(void);
extern void func_1154A8(void);
extern void func_115630(int *winner, char *draw);
extern int func_1157D0(void);
extern void func_114B98(int a, int b, int c, int d);

static __inline__ void UpdateExit(void)
{
    if (D_001AB948 == 0)
        return;
    D_001AB954 -= 1;
    if (D_001AB954 < 1) {
        if (D_001AB958 == 0) {
            SND_StopSoundsImmediate__Fb(1);
            D_001AB958 = 1;
        }
        if (D_001AB954 < 0) {
            func_0008E8(0);
            func_0A3E88();
            D_001AB949 = 1;
            return;
        }
    }
    func_115768(D_001C3920 != 0x10);
}

void func_114690(void)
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
    state = func_112590();
    switch (state) {
    case 0:
        for (i = 0; i < 2; i++) {
            if (func_0A13F8(i, -0x32) == 0) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 32 of 217 words differ */
                    func_0A1660(i, D_001C2D58, -0x32, 0xFFFFFFFF);
                } while (0);
            }
        }
        if (func_115590() != 0)
            return;
        if (D_001AB95C != 0 && (float)D_001AB95C < D_001D1920) {
            v = D_001AB950;
            flag = v == -1;
            func_114CC0(v);
            func_114B98(1, flag, 0x5A, 0);
            return;
        }
        p = D_002D0CB8;
        for (n = 0; n < 2; n++) {
            if (D_001AB948 != 0) {
                func_115460();
                break;
            }
            func_114F58((struct Obj *)p);
            p++;
        }
        break;
    case 1:
        if (func_115590() != 0)
            return;
        if (D_001AB95C != 0 && (float)D_001AB95C < D_001D1920) {
            func_115630(&winner1, (char *)&draw1);
            func_114CC0(winner1);
            func_114B98(1, draw1, 0x5A, 0);
            return;
        }
        p = D_002D0CB8;
        for (n = 0; n < 2; n++) {
            if (D_001AB948 != 0) {
                func_115460();
                break;
            }
            func_114FC0(p);
            p++;
        }
        if (D_001AB948 == 0)
            func_1157D0();
        break;
    case 2:
        if (func_115590() != 0)
            return;
        if (D_001AB95C != 0 && (float)D_001AB95C < D_001D1920) {
            func_115630(&winner2, (char *)&draw2);
            func_114CC0(winner2);
            func_114B98(1, draw2, 0x5A, 0);
            return;
        }
        p = D_002D0CB8;
        for (n = 0; n < 2; n++) {
            if (D_001AB948 != 0) {
                func_115460();
                break;
            }
            func_115190(p);
            p++;
        }
        if (D_001AB948 == 0)
            func_1157D0();
        break;
    }
    if (D_001AB95C != 0)
        func_1154A8();
}
