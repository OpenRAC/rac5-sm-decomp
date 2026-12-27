/* RAC5 role
 * Symbol: func_192BA0
 * Name: FadeHealthPickup
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Starts a 1.5-unit fade of the pink ring, triggers an optional attached
 *   effect and enters state five with about 30 ticks left.
 * Evidence: func_1925D0 calls this when the first countdown expires. func_0DAEF0 fades
 *   the group and func_1921A8 retires the pickup after the second countdown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x194040
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern void func_1C3F88(unsigned int *record);
extern void func_0DAEF0(float scale, char *out, unsigned int color);
extern void func_07D450(char *object, char *listener, float a, float b, float c, float d, char *e, int f, int g, int h, int i, int j);
extern char *D_1F27C4;
void func_192BA0(char *object, char *argument)
{
    unsigned int record[2];
    char *resource = *(char **)(object + 0x54);
    char *state = *(char **)(object + 0x58);
    record[0] = *(unsigned int *)(argument + 0x59C);
    record[1] = 0xFFFF8080U;
    func_1C3F88(record);
    func_0DAEF0(1.5f, state + 0x28, 0xFF8080U);
    if (D_1F27C4)
        func_07D450(object, D_1F27C4, *(float *)(D_1F27C4 + 0x14), *(float *)(D_1F27C4 + 0x18), *(float *)(D_1F27C4 + 0x1C), *(float *)(D_1F27C4 + 0x20), 0, 0, 0, 0, 0, 1);
    object[0x45] = 5;
    *(float *)(resource + 0x1C) = (36.0007171630859375f / STEP);
}
