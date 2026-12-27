/* RAC5 role
 * Symbol: func_19D370
 * Name: FadeHealthPickup
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Starts a 1.5-unit fade of the pink ring, triggers an optional attached
 *   effect and enters state five with about 30 ticks left.
 * Evidence: func_19CDA0 calls this when the first countdown expires. func_0DDC40 fades
 *   the group and func_19C978 retires the pickup after the second countdown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x19E818
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern void func_1DB820(unsigned int *record);
extern void func_0DDC40(float scale, char *out, unsigned int color);
extern void func_0809D0(char *object, char *listener, float a, float b, float c, float d, char *e, int f, int g, int h, int i, int j);
extern char *D_20896C;
void func_19D370(char *object, char *argument)
{
    unsigned int record[2];
    char *resource = *(char **)(object + 0x54);
    char *state = *(char **)(object + 0x58);
    record[0] = *(unsigned int *)(argument + 0x59C);
    record[1] = 0xFFFF8080U;
    func_1DB820(record);
    func_0DDC40(1.5f, state + 0x28, 0xFF8080U);
    if (D_20896C)
        func_0809D0(object, D_20896C, *(float *)(D_20896C + 0x14), *(float *)(D_20896C + 0x18), *(float *)(D_20896C + 0x1C), *(float *)(D_20896C + 0x20), 0, 0, 0, 0, 0, 1);
    object[0x45] = 5;
    *(float *)(resource + 0x1C) = (36.0007171630859375f / STEP);
}
