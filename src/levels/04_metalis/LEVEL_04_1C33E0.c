/* RAC5 role
 * Symbol: func_1C33E0
 * Name: SetColoredState
 * Kind: inferred
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Requests a new state for an object. Does nothing when the object
 *   is in a state that refuses changes, or when it is already in the new state
 *   and the third argument is 0. Otherwise it stores the state and the
 *   animation number that belongs to it and sets the color of the state.
 *   Without the third argument it also plays a sound and shows a short streak.
 * Evidence: func_1C5E78 tests the current state, func_1C61B0 sets the color,
 *   func_083E30 starts a positional sound from D_003B392C and func_1C34F8
 *   creates a streak particle. The class of the object and the names of the
 *   states are not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1C33E0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1C33E0 */
extern int func_1C5E78(char *);
extern void func_1C61B0(char *, int);
extern void func_1C34F8(char *, int, int);
extern void func_083E30(char *, char *, int, int, int, int, int, int, float, float, float, float);
extern char *D_003B392C;

void func_1C33E0(char *self, int val, int flag)
{
    unsigned char v;
    char *sub;
    char *g;

    v = (unsigned char)val;
    if (!func_1C5E78(self)) {
        return;
    }
    sub = *(char **)(self + 0x58);
    if (*(unsigned char *)(sub + 0xc0) == v && flag == 0) {
        return;
    }
    *(unsigned char *)(sub + 0xc0) = v;
    if (v < 6) {
        switch (v) {
        case 0:
            *(int *)(self + 0x70) = 0;
            *(unsigned char *)(sub + 0xc1) = 3;
            break;
        case 1:
            *(unsigned char *)(sub + 0xc1) = 4;
            break;
        case 2:
            *(unsigned char *)(sub + 0xc1) = 7;
            break;
        case 3:
            *(unsigned char *)(sub + 0xc1) = 14;
            break;
        case 4:
            *(unsigned char *)(sub + 0xc1) = 20;
            break;
        case 5:
            *(unsigned char *)(sub + 0xc1) = 29;
            break;
        }
    }
    func_1C61B0(self, v);
    if (!flag) {
        g = D_003B392C;
        if (g) {
            func_083E30(self, g, 0, 0, 0, 0, 0, 1,
                        *(float *)(g + 0x14), *(float *)(g + 0x18),
                        *(float *)(g + 0x1c), *(float *)(g + 0x20));
        }
        func_1C34F8(self, 0x14, 7);
    }
}
