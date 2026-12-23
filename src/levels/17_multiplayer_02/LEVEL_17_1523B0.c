/* LEVEL_17:0x1523B0 -- placement copy of LEVEL_16_159FC8.c: tests two candidate targets and applies a state-dependent effect to each. */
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
extern int D_001C3920;
extern char D_001C7288[];
extern void *func_112478(int index);
extern int func_1524C0(O *o, T *t);
extern void func_036DA8(T *t, int a, int b, float *p, int c, O *o, float f);
extern int func_0A13F8(int a, int b);
extern void func_0A1660(int a, char *b, int c, unsigned d);

void func_1523B0(O *o)
{
    unsigned i;
    int m;
    W *w;
    T *t;
    for (i = 0; i < 2; i++) {
        t = func_112478(i);
        if (t == 0)
            continue;
        if (func_1524C0(o, t) == 0)
            continue;
        func_036DA8(t, 2, 1, o->p, 0, o, 0.0f);
        m = D_001C3920;
        if (m == 0x10) {
            w = o->f58;
            w->f1C = (int)t;
            w->f18 |= 1;
        }
        if (m == 0x11) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                if (func_0A13F8(t->fF4 - 1, -0x6A) == 0)
                    func_0A1660(t->fF4 - 1, D_001C7288, -0x6A, 0xFFFFFFFF);
            } while (0);
        }
    }
}

/* RAC5 role
 * Symbol: func_1523B0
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
 *   func_1524C0 tests a sphere at the player against the shape of the
 *   object, and func_036DA8 is the accepted hit function of multiplayer
 *   characters. D_001C7288 is mp42_destroy_forcefield; func_0A13F8 reads
 *   the shown mark of a message that func_0A1660 sets. The hint callback of
 *   the class reads the mark and the player at 0x18 and 0x1C.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1523B0; 2 complete USA placements
 *   share this behavior
 */
