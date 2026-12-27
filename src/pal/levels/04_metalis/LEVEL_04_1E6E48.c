/* RAC5 role
 * Symbol: func_1E6E48
 * Name: StepArrivalFade
 * Kind: inferred
 * Subsystem: Effects / Timed object effects
 * Confidence: medium
 * Behavior: Refreshes the active arrival effect. During the fade, subtracts about 0.267
 *   per step and switches off when the remaining value reaches zero.
 * Evidence: The torso arrival handler calls this after each state update. Both active
 *   paths pass the same shared data to func_07E1F8.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1E82E8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern char D_003B3EF0[];

void func_07E1F8(char *a, char *b);

void func_1E6E48(char *a0, void *a1)
{
    unsigned char v;
    float f;

    v = *(unsigned char *)(a0 + 0x28);
    if (v == 1) {
        func_07E1F8(a0, D_003B3EF0);
    } else if (v == 2) {
        f = *(float *)(a0 + 0x24) - (0.2222222238779068f * STEP);
        *(float *)(a0 + 0x24) = f;
        if (f <= 0.0f) {
            *(unsigned char *)(a0 + 0x28) = 0;
        } else {
            func_07E1F8(a0, D_003B3EF0);
        }
    }
}
