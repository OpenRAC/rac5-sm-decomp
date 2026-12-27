/* RAC5 role
 * Symbol: func_1A4AD0
 * Name: StartHealthPickupEffect
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Orients the ring around the recipient, emits sprites and applies the health
 *   change. Saves the recipient and enters state three with a countdown near 37.5
 *   ticks.
 * Evidence: func_03A980 raises the recipient's value toward its limit. func_1A4A50
 *   counts down to the fade while retaining the same link.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1A5F88
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern void func_0DEE10(char *a, int b, float c, float d);
extern void func_1A4B60(char *o);
extern void func_1A4758(int *p);
extern void func_03A980(char *record);

void func_1A4AD0(char *a0, char *a1)
{
    char *s3;
    char *s2;
    float tmp[4];

    s3 = *(char **)(a0 + 0x58);
    s2 = *(char **)(a0 + 0x54);
    func_0DEE10(s3 + 0x28, *(int *)(a1 + 0x59C), 4.0f, *(float *)(a1 + 0x368));
    func_1A4B60(a0);
    func_1A4758((int *)a0);
    ((int (*)(char *record))func_03A980)(a1);
    *(float *)(s2 + 0x18) = (45.00089645385742f / STEP);
    *(char **)s3 = a1;
    a0[0x45] = 3;
}
