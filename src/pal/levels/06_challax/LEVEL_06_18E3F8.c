/* RAC5 role
 * Symbol: func_18E3F8
 * Name: UpdateNapalmBubble
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Follows a flagged target while it remains in mode one. Increases the bubble
 *   scale by 1/50 and reduces opacity by five each update. Ends the effect when the
 *   scale exceeds 0.85 or the target leaves mode one.
 * Evidence: The NapalmBubble callback writes the same scale on all three axes. Both
 *   exit paths call func_18E4F8 before removing the bubble.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x18F8E8
 */
struct Mat;
struct Mat43;

extern void func_18E4F8(char *object);
extern void func_076268(char *object, int flag);
extern void func_11E9C0(struct Mat *o, struct Mat43 *a, struct Mat *b);
extern void func_11A210(char *a, char *b);

void func_18E3F8(char *object)
{
    char *state;
    char *target;
    float t;

    state = *(char **)(object + 0x58);
    target = *(char **)(state + 4);
    if (target != 0) {
        if ((*(unsigned int *)(target + 0x64) & 0xF) != 1) {
            func_18E4F8(object);
            func_076268(object, 1);
            return;
        }
        if ((*(unsigned int *)(*(char **)(*(char **)(target + 0x40) + 0x10) + 0x3C) & 8) != 0) {
            func_11E9C0((struct Mat *)object, (struct Mat43 *)(state + 0x38), (struct Mat *)target);
            func_11A210(state + 8, *(char **)(state + 4));
        }
    }
    *(float *)state = *(float *)state + (1.0f / 50.0f);
    *(float *)object = *(float *)state;
    *(float *)(object + 0x14) = *(float *)state;
    t = *(float *)state;
    *(unsigned char *)(object + 0x79) = *(unsigned char *)(object + 0x79) + 0xFB;
    *(float *)(object + 0x28) = t;
    if (0.85f < *(float *)state) {
        func_18E4F8(object);
        func_076268(object, 1);
    }
}
