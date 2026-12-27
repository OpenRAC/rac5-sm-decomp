/* RAC5 role
 * Symbol: func_17D6A0
 * Name: HandleRaceExitPrompt
 * Kind: descriptive
 * Subsystem: Skyboard / Race rules
 * Confidence: high
 * Behavior: Shows message 0x1637 with option 0x164B until acknowledged. Then marks the
 *   race for exit and starts the results transition.
 * Evidence: func_0C0CA8 consumes the dialog result. A nonzero answer sets the flag at
 *   0xB0 and func_17D710 requests state 5.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x17EAA0
 */
struct Sub14 {
    char pad0[0xB0];
    unsigned char bB0;
};

struct Obj14 {
    char pad0[0x58];
    struct Sub14 *p58;
};

int func_0C0CA8(void);
int func_0B30D0(int v);
void func_17D710(struct Obj14 *p);
void *func_123C28(int id);
void func_0C0B58(void *a, void *b);

void func_17D6A0(struct Obj14 *a0)
{
    int r;
    void *p1;
    void *p2;

    r = func_0C0CA8();
    if (r != 0) {
        func_0B30D0(0x16);
        a0->p58->bB0 = 1;
        func_17D710(a0);
    } else {
        p1 = func_123C28(0x1637);
        p2 = func_123C28(0x164B);
        func_0C0B58(p1, p2);
    }
}
