/* RAC5 role
 * Symbol: func_1ADEA0
 * Name: UpdateNapalmBubble
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Follows a flagged target while it remains in mode one. Increases the bubble
 *   scale by 1/50 and reduces opacity by five each update. Ends the effect when the
 *   scale exceeds 0.85 or the target leaves mode one.
 * Evidence: The NapalmBubble callback writes the same scale on all three axes. Both
 *   exit paths call func_1ADFA0 before removing the bubble.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1AF368
 */
struct Mat;
struct Mat43;

extern void func_1ADFA0(char *object);
extern void func_082F58(char *object, int flag);
extern void func_12E8A8(struct Mat *o, struct Mat43 *a, struct Mat *b);
extern void func_129ED0(char *a, char *b);

void func_1ADEA0(char *object)
{
    char *state;
    char *target;
    float t;

    state = *(char **)(object + 0x58);
    target = *(char **)(state + 4);
    if (target != 0) {
        if ((*(unsigned int *)(target + 0x64) & 0xF) != 1) {
            func_1ADFA0(object);
            func_082F58(object, 1);
            return;
        }
        if ((*(unsigned int *)(*(char **)(*(char **)(target + 0x40) + 0x10) + 0x3C) & 8) != 0) {
            func_12E8A8((struct Mat *)object, (struct Mat43 *)(state + 0x38), (struct Mat *)target);
            func_129ED0(state + 8, *(char **)(state + 4));
        }
    }
    *(float *)state = *(float *)state + (1.0f / 50.0f);
    *(float *)object = *(float *)state;
    *(float *)(object + 0x14) = *(float *)state;
    t = *(float *)state;
    *(unsigned char *)(object + 0x79) = *(unsigned char *)(object + 0x79) + 0xFB;
    *(float *)(object + 0x28) = t;
    if (0.85f < *(float *)state) {
        func_1ADFA0(object);
        func_082F58(object, 1);
    }
}
