/* RAC5 role
 * Symbol: func_12C720
 * Name: InitBlasterEffect
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Sets the effect color to 0xFF7FCCFF and the scaled value to six. Clears the
 *   two outer words of the record.
 * Evidence: Both Blaster and BlasterAkimbo activation call this initializer. The value
 *   is five times 30/25, but its units are unclear.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x12D9F0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int f_00;
    int f_04;
    float f_08;
    int f_0C;
} Rec;

void func_12C720(Rec *p)
{
    p->f_04 = (int)0xFF7FCCFF;
    p->f_08 = (5.0f * STEP);
    p->f_0C = 0;
    p->f_00 = 0;
}
