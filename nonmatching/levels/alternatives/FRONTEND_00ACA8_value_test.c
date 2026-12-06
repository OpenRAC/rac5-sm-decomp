/* USA FRONTEND.REL:0x00ACA8, 324-byte C alternative (6 December 2026); no matching credit.
 * Steps a fade state's intensity toward its target each frame and updates the shared volume-fade owner and output gain.
 * gnu-ee-trial profile, default assembler: 316/324 bytes, 63 differing words.
 * Retail does not fold the volume-zero branch: it reloads the intensity after the store. Testing a computed value (`hit = old != 0 && intensity == 0; if (hit)`) keeps that branch unfolded, and the falling step first with a rise-frames test matches the retail if/else order (the retained form links 280 bytes, 68 differing words). Retail still reloads the rise-frame count after the step add, and stores zero to the owner global before building the first volume argument.
 * Reopen with the form that makes the rise-frame count a memory reload and keeps the zero store ahead of the argument build.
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
    int newInt;
    int hit;

    if (fade->controlsVolume && D_0002B194 != 0 && D_0002B194 != fade)
        return;

    oldIntensity = fade->intensity;
    if (fade->riseFrames == 0)
        newInt = oldIntensity - fade->fallingStep;
    else
        newInt = oldIntensity + fade->risingStep;
    fade->intensity = newInt;

    if (--fade->riseFrames < 0)
        fade->riseFrames = 0;
    if (fade->intensity > fade->maximum)
        fade->intensity = fade->maximum;
    if (fade->intensity < 0)
        fade->intensity = 0;
    if (fade->controlsVolume) {
        hit = oldIntensity != 0 && fade->intensity == 0;
        if (hit) {
            D_0002B194 = 0;
            func_003420((255 - fade->intensity) / 255.0f);
        }
        if (D_0002B194 == 0 && fade->intensity != 0)
            D_0002B194 = fade;
        if (D_0002B194 == fade)
            func_003420((255 - fade->intensity) / 255.0f);
    }
}
