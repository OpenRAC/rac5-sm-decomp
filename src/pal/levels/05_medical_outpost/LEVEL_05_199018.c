/* RAC5 role
 * Symbol: func_199018
 * Name: FadeHealthPickup
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Starts a 1.5-unit fade of the pink ring, triggers an optional attached
 *   effect and enters state five with about 30 ticks left.
 * Evidence: func_198A48 calls this when the first countdown expires. func_0DBF78 fades
 *   the group and func_198620 retires the pickup after the second countdown.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x19A4B0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern void func_1CAC18(unsigned int *record);
extern void func_0DBF78(float scale, char *out, unsigned int color);
extern void func_07E070(char *object, char *listener, float a, float b, float c, float d, char *e, int f, int g, int h, int i, int j);
extern char *D_1F7B0C;
void func_199018(char *object, char *argument)
{
    unsigned int record[2];
    char *resource = *(char **)(object + 0x54);
    char *state = *(char **)(object + 0x58);
    record[0] = *(unsigned int *)(argument + 0x59C);
    record[1] = 0xFFFF8080U;
    func_1CAC18(record);
    func_0DBF78(1.5f, state + 0x28, 0xFF8080U);
    if (D_1F7B0C)
        func_07E070(object, D_1F7B0C, *(float *)(D_1F7B0C + 0x14), *(float *)(D_1F7B0C + 0x18), *(float *)(D_1F7B0C + 0x1C), *(float *)(D_1F7B0C + 0x20), 0, 0, 0, 0, 0, 1);
    object[0x45] = 5;
    *(float *)(resource + 0x1C) = (36.0007171630859375f / STEP);
}
