/* RAC5 role
 * Symbol: func_113CB8
 * Name: UpdateTwoSideMatchRules
 * Kind: descriptive
 * Subsystem: Multiplayer / Match rules
 * Confidence: high
 * Behavior: Per-frame update of the rules of a match between two sides.
 *   After the end was requested it counts down, stops the sounds and leaves
 *   the match. Then it runs the rule of the current mode for both sides, which
 *   can end the match early, and ends it with the winner or a draw when the
 *   time limit is reached.
 * Evidence: func_111BB8 returns the mode, func_114BD8 ends the match when
 *   one side is left, func_114308 stores the winner, func_1141E0 requests the
 *   end and func_114C78 finds the best side and reports a draw. The
 *   multiplayer frame update at LEVEL_16:0x1134D0 calls it. The name of each
 *   mode is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x113CB8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x113CB8 */
struct Obj;

typedef struct {
    int id;
    void *players[4];
    unsigned int flags;
    int val;
} Slot;

extern unsigned char D_001B97D0;
extern unsigned char D_001B97D1;
extern int D_001B97D8;
extern int D_001B97DC;
extern unsigned char D_001B97E0;
extern int D_001B97E4;
extern int D_001D1A20;
extern float D_001E09A0;
extern Slot D_002DFD38[2];
extern char D_001D0E58[];

extern void SND_StopSoundsImmediate__Fb(int flag);
extern void func_0008E8(int a);
extern void func_0A39A0(void);
extern void func_114DB0(int a0);
extern unsigned int func_111BB8(void);
extern int func_0A0F10(int slot, int key);
extern int func_0A1178(int slot, const void *voice, int key, unsigned int time);
extern int func_114BD8(void);
extern void func_114308(int value);
extern void func_1145A0(struct Obj *o);
extern void func_114608(Slot *o);
extern void func_1147D8(Slot *o);
extern void func_114AA8(void);
extern void func_114AF0(void);
extern void func_114C78(int *winner, char *draw);
extern int func_114E18(void);
extern void func_1141E0(int a, int b, int c, int d);

static __inline__ void UpdateExit(void)
{
    if (D_001B97D0 == 0)
        return;
    D_001B97DC -= 1;
    if (D_001B97DC < 1) {
        if (D_001B97E0 == 0) {
            SND_StopSoundsImmediate__Fb(1);
            D_001B97E0 = 1;
        }
        if (D_001B97DC < 0) {
            func_0008E8(0);
            func_0A39A0();
            D_001B97D1 = 1;
            return;
        }
    }
    func_114DB0(D_001D1A20 != 0x10);
}

void func_113CB8(void)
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
    state = func_111BB8();
    switch (state) {
    case 0:
        for (i = 0; i < 2; i++) {
            if (func_0A0F10(i, -0x32) == 0) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 32 of 217 words differ */
                    func_0A1178(i, D_001D0E58, -0x32, 0xFFFFFFFF);
                } while (0);
            }
        }
        if (func_114BD8() != 0)
            return;
        if (D_001B97E4 != 0 && (float)D_001B97E4 < D_001E09A0) {
            v = D_001B97D8;
            flag = v == -1;
            func_114308(v);
            func_1141E0(1, flag, 0x5A, 0);
            return;
        }
        p = D_002DFD38;
        for (n = 0; n < 2; n++) {
            if (D_001B97D0 != 0) {
                func_114AA8();
                break;
            }
            func_1145A0((struct Obj *)p);
            p++;
        }
        break;
    case 1:
        if (func_114BD8() != 0)
            return;
        if (D_001B97E4 != 0 && (float)D_001B97E4 < D_001E09A0) {
            func_114C78(&winner1, (char *)&draw1);
            func_114308(winner1);
            func_1141E0(1, draw1, 0x5A, 0);
            return;
        }
        p = D_002DFD38;
        for (n = 0; n < 2; n++) {
            if (D_001B97D0 != 0) {
                func_114AA8();
                break;
            }
            func_114608(p);
            p++;
        }
        if (D_001B97D0 == 0)
            func_114E18();
        break;
    case 2:
        if (func_114BD8() != 0)
            return;
        if (D_001B97E4 != 0 && (float)D_001B97E4 < D_001E09A0) {
            func_114C78(&winner2, (char *)&draw2);
            func_114308(winner2);
            func_1141E0(1, draw2, 0x5A, 0);
            return;
        }
        p = D_002DFD38;
        for (n = 0; n < 2; n++) {
            if (D_001B97D0 != 0) {
                func_114AA8();
                break;
            }
            func_1147D8(p);
            p++;
        }
        if (D_001B97D0 == 0)
            func_114E18();
        break;
    }
    if (D_001B97E4 != 0)
        func_114AF0();
}
