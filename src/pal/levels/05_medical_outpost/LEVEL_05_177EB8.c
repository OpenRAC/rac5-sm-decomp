/* RAC5 role
 * Symbol: func_177EB8
 * Name: ResetBurstState
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Resets the slot fields and sets the timing values before updating the object.
 * Evidence: The writes at 0x290 and 0x264 precede func_07A398.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x1792E0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad_00[0xD];
    unsigned char b;
} Flags;

extern int D_002096F0;
extern Flags D_0021CC30;
extern void func_0127B0(float *p, float f0, float f1, float f2, float f3, float f4, float f5);
extern void func_07A398(char *o, int a, int b, int c, float f0, float f1);

void func_177EB8(char *o, char *p)
{
    char *s;

    s = *(char **)(o + 0x58);
    o[0x46] = 2;
    *(int *)(o + 0x64) |= 0x40000;
    if (*(float *)(s + 0xE8) == 0.0f && *(unsigned char *)(p + 0x21C) != 0) {
        func_0127B0((float *)(o + 0x30), 25.0f, 144.0f, 20.0f, 8.0f, 10.0f, 0.3f);
        *(unsigned char *)(s + 0xC) = 1;
    }
    *(float *)(s + 0x294) = 0.0f;
    *(float *)(s + 0x290) = (2.0f / STEP);
    *(float *)(s + 0x264) = (0.06666667f * STEP);
    func_07A398(o, 3, 0, 1, 0.1f, *(float *)(s + 0x294));
    if (D_002096F0 == 7 && (unsigned int)(D_0021CC30.b - 1) < 0x3F) {
        D_0021CC30.b = 0x80;
    } else if (D_002096F0 == 9 && (unsigned int)(D_0021CC30.b - 1) < 0x3F) {
        D_0021CC30.b = 0x80;
    }
}
