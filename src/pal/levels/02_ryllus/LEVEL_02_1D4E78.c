/* RAC5 role
 * Symbol: func_1D4E78
 * Name: SelectStoneIdolTargetState
 * Kind: descriptive
 * Subsystem: Actors / Targeting
 * Confidence: high
 * Behavior: Waits for the Stone Idol animation to finish, sets the short counter to 12
 *   and selects the next targeting state.
 * Evidence: StoneIdolUpdate calls this handler. EnterTargetingState receives the
 *   current state and the low byte of the selection.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1D6370
 */
struct Obj {
    char pad_00[0x45];
    unsigned char b_45;
    char pad_46[0x54 - 0x46];
    struct Sub *p_54;
};

struct Sub {
    char pad_00[0x46];
    short h_46;
};

int func_0833A0(struct Obj *a0, int a1);
int func_1D4908(struct Obj *a0);
void func_1D4568(struct Obj *a0, int a1, int a2);

void func_1D4E78(struct Obj *a0)
{
    struct Sub *s1;
    int r;

    s1 = a0->p_54;
    r = func_0833A0(a0, 0);
    if (r != 0) {
        s1->h_46 = 12;
        r = func_1D4908(a0);
        func_1D4568(a0, a0->b_45, r & 0xFF);
    }
}
