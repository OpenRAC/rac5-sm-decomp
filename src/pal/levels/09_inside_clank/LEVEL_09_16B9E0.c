/* RAC5 role
 * Symbol: func_16B9E0
 * Name: InitRotationAndSound
 * Kind: descriptive
 * Subsystem: Sound / Positional
 * Confidence: medium
 * Behavior: Caches the sine and cosine of 19.2 degrees and looks up the associated
 *   sound.
 * Evidence: The positive square root supplies the sine. The sound lookup uses key
 *   0xE5BB22E4, whose clip name is unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x16CD40
 */
typedef struct GDE_Sound GDE_Sound;

extern float cosf(float x);
extern float sqrtf(float x);
extern GDE_Sound *func_123000(unsigned int signature);
extern float D_0037D568;
extern float D_0037D56C;
extern GDE_Sound *D_0037D574;

void func_16B9E0(void)
{
    float c;
    float s;

    c = cosf(0.3351032f);
    s = sqrtf(1.0f - c * c);
    D_0037D568 = s;
    D_0037D56C = c;
    D_0037D574 = func_123000(0xE5BB22E4u);
}
