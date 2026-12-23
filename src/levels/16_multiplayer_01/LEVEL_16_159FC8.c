/* LEVEL_16:0x159FC8 -- tests two candidate targets and applies a state-dependent effect to each. */
typedef struct W {
    char pad0[0x18];
    int f18;
    int f1C;
} W;
typedef struct T {
    char padF4[0xF4];
    int fF4;
} T;
typedef struct O {
    char pad0[0x30];
    float p[3];
    char pad3C[0x1C];
    W *f58;
} O;
extern int D_001D04A0;
extern char D_001D4F40[];
extern void *func_112CE8(int index);
extern int func_15A0D8(O *o, T *t);
extern void func_037458(T *t, int a, int b, float *p, int c, O *o, float f);
extern int func_0A1F18(int a, int b);
extern void func_0A2180(int a, char *b, int c, unsigned d);

void func_159FC8(O *o)
{
    unsigned i;
    int m;
    W *w;
    T *t;
    for (i = 0; i < 2; i++) {
        t = func_112CE8(i);
        if (t == 0)
            continue;
        if (func_15A0D8(o, t) == 0)
            continue;
        func_037458(t, 2, 1, o->p, 0, o, 0.0f);
        m = D_001D04A0;
        if (m == 0x10) {
            w = o->f58;
            w->f1C = (int)t;
            w->f18 |= 1;
        }
        if (m == 0x11) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                if (func_0A1F18(t->fF4 - 1, -0x6A) == 0)
                    func_0A2180(t->fF4 - 1, D_001D4F40, -0x6A, 0xFFFFFFFF);
            } while (0);
        }
    }
}

/* RAC5 role
 * Symbol: func_159FC8
 * Name: CheckForcefieldContact
 * Kind: descriptive
 * Subsystem: Multiplayer / Force field
 * Confidence: high
 * Behavior: Tests both players against a force field. A player who touches
 *   it gets a hit of 0 damage from the place of the field. On the first
 *   multiplayer level, number 0x10, the field then stores this player and
 *   marks itself for the hint. On the second, number 0x11, the player gets
 *   the message to destroy the force field, only once.
 * Evidence: The update of the class LevelMP01Forcefield ends in this call.
 *   func_15A0D8 tests a sphere at the player against the shape of the
 *   object, and func_037458 is the accepted hit function of multiplayer
 *   characters. D_001D4F40 is mp42_destroy_forcefield; func_0A1F18 reads
 *   the shown mark of a message that func_0A2180 sets. The hint callback of
 *   the class reads the mark and the player at 0x18 and 0x1C.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x159FC8; 2 complete USA placements
 *   share this behavior
 */
