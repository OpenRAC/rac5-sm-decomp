/* RAC5 role
 * Symbol: func_073ED0
 * Name: CheckAnimationEnd
 * Kind: descriptive
 * Subsystem: Hero / Animation
 * Confidence: high
 * Behavior: Read and clear the animation end flag or predict whether playback will pass
 *   the end in the next 1/25 s. A guarded clip returns zero.
 * Evidence: func_07EAA8 delegates to func_07EA48, which consumes bit 2. The predictive
 *   path compares time plus speed divided by 25 strictly against the clip length.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x074010
 */
int func_07EAA8(void *p);
int func_07EA68(void *p);
void *func_088BE8_dummy(void);

int func_073ED0(char *a0, int a1)
{
    char *s0;
    char *v3;
    char *a4;
    float f0;
    float f1;
    float f2;

    if (a1 != 0) {
        s0 = *(char **)(a0 + 0x48);
        if (func_07EA68(s0) != 0) {
            return 0;
        }
        f2 = *(float *)(s0 + 0x8) * (1.0f / 25.0f);
        v3 = *(char **)(s0 + 0x14);
        f0 = *(float *)(v3 + 0x8) + f2;
        a4 = *(char **)(v3 + 0x4);
        f1 = *(float *)(a4 + 0x28);
        if (f1 < f0) {
            return 1;
        }
        return 0;
    }
    return func_07EAA8(*(char **)(a0 + 0x48));
}
