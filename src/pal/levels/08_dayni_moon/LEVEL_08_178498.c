/* RAC5 role
 * Symbol: func_178498
 * Name: ClearFlagAndArmTimer
 * Kind: descriptive
 * Subsystem: Object states
 * Confidence: medium
 * Behavior: Clears a linked byte and sets the timer to 1500 except in states
 *   2 and 3.
 * Evidence: The state test guards the write at 0x70. The flag purpose is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1797C8
 */

typedef struct {
    char pad[0x16];
    char b_16;
} Sub;

typedef struct {
    char pad_00[0x45];
    unsigned char b_45;
    char pad_46[0x12];
    Sub *p_58;
    char pad_5C[0x14];
    float f_70;
} Obj;

void func_178498(Obj *a0)
{
    a0->p_58->b_16 = 0;
    if ((unsigned)(a0->b_45 - 2) >= 2)
        a0->f_70 = 1500.0f;
}
