/* USA FRONTEND.REL:0x00ACA8, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 280/324 bytes, 68 differing words, first difference +0x28.
 * Isolated links reproduced the complete body at 0/21 placements.
 * Reopen: Recover the state-pointer and current-intensity reloads across both volume-helper calls, then resolve the module-local state and helper bindings.
 * No matching credit.
 */
typedef struct FadeState {
    int maximum;
    unsigned char risingStep;
    unsigned char fallingStep;
    unsigned char pad06[2];
    int intensity;
    unsigned int field0c;
    int riseFrames;
    unsigned char controlsVolume;
} FadeState;

extern FadeState *D_0002B194;
extern void func_003420(float);

void func_00ACA8(FadeState *fade)
{
    int oldIntensity;

    if (fade->controlsVolume && D_0002B194 != 0 && D_0002B194 != fade)
        return;

    oldIntensity = fade->intensity;
    if (fade->riseFrames != 0)
        fade->intensity = oldIntensity + fade->risingStep;
    else
        fade->intensity = oldIntensity - fade->fallingStep;

    if (--fade->riseFrames < 0)
        fade->riseFrames = 0;
    if (fade->intensity > fade->maximum)
        fade->intensity = fade->maximum;
    if (fade->intensity < 0)
        fade->intensity = 0;
    if (fade->controlsVolume) {
        if (oldIntensity != 0 && fade->intensity == 0) {
            D_0002B194 = 0;
            func_003420((255 - fade->intensity) / 255.0f);
        }
        if (D_0002B194 == 0 && fade->intensity != 0)
            D_0002B194 = fade;
        if (D_0002B194 == fade)
            func_003420((255 - fade->intensity) / 255.0f);
    }
}
