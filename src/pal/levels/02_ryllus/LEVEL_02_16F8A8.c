/* RAC5 role
 * Symbol: func_16F8A8
 * Name: FadeBouncingFragment
 * Kind: descriptive
 * Subsystem: Effects / Debris
 * Confidence: high
 * Behavior: Reduces the fragment alpha by 13.6 when the result is nonnegative. Requests
 *   removal at 18.75 frames.
 * Evidence: The final bounce state calls this routine. The packed color keeps its low
 *   three bytes.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x170C18
 */
typedef struct S {
    char pad0[0x68];
    unsigned int w;
    char pad6C[4];
    float t;
} S;
extern unsigned int func_1FFF10(float);
extern void func_082F58(S *, int);
void func_16F8A8(S *s)
{
    float v = (float)(s->w >> 24) - 13.6f;
    if (v >= 0.0f)
        s->w = (func_1FFF10(v) << 24) | (s->w & 0xFFFFFF);
    if (s->t >= 18.75f)
        func_082F58(s, 1);
}
