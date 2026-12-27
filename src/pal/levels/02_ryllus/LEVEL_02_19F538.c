/* RAC5 role
 * Symbol: func_19F538
 * Name: ReverseBeamFade
 * Kind: descriptive
 * Subsystem: Effects / Beam
 * Confidence: high
 * Behavior: Steps the beam color in the opposite direction. Returns to state zero and
 *   clears the timer once its previous value exceeds 16.66675.
 * Evidence: The same controller calls both fade paths. This one passes zero to
 *   StepColorFade and skips the contact test.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1A09B8
 */
struct Obj10 {
    char pad0[0x45];
    unsigned char b45;
    char pad1[0x70 - 0x46];
    float f70;
};

void func_19F808(struct Obj10 *p, int v);
void func_19F998(struct Obj10 *p);

void func_19F538(struct Obj10 *a0)
{
    float tmp;
    float old;

    tmp = a0->f70;
    old = tmp;
    tmp = tmp + 1.0f;
    a0->f70 = tmp;
    if (16.66675f < old) {
        a0->b45 = 0;
        *(int *)&a0->f70 = 0;
    }
    func_19F808(a0, 0);
    func_19F998(a0);
}
