/* RAC5 role
 * Symbol: func_1E2648
 * Name: UpdatePathActorUntilDead
 * Kind: inferred
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: Moves an actor one step along its path with func_02FD88. When
 *   the health value at 0x70 is zero or less, asks the first function of the
 *   state table for the next state and passes it to the second one.
 * Evidence: func_02FD88 receives the step value D_002167C0, the placement
 *   record, the actor, the settings D_00234340 and flag 2. The state table is
 *   the first word of the record at 0x58. That the value at 0x70 is the health
 *   follows its use in other actors.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1E2648; one complete USA placement
 */

/* LEVEL_10.REL:0x1E2648 */
extern char D_002167C0[];
extern char D_00234340[];
extern void func_02FD88(float amount, void *out, void *actor, void *other, unsigned int flags);

void func_1E2648(char *a0)
{
    char *s0;
    char *p;
    int r;
    void **fn;

    s0 = *(char **)(a0 + 0x58);
    func_02FD88(*(float *)D_002167C0, *(void **)(a0 + 0x54), a0, D_00234340, 2);
    if (*(float *)(a0 + 0x70) <= 0.0f) {
        p = *(char **)s0;
        fn = (void **)p;
        r = ((int (*)(void *))fn[0])(a0);
        ((void (*)(void *, int))fn[1])(a0, r);
    }
}
