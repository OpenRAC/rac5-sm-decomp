/* RAC5 role
 * Symbol: func_167DA8
 * Name: InitRotationAndSound
 * Kind: descriptive
 * Subsystem: Sound / Positional
 * Confidence: medium
 * Behavior: Caches the sine and cosine of 19.2 degrees and looks up the associated
 *   sound.
 * Evidence: The positive square root supplies the sine. The sound lookup uses key
 *   0xE5BB22E4, whose clip name is unknown.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x169100
 */
typedef struct GDE_Sound GDE_Sound;

extern float cosf(float x);
extern float sqrtf(float x);
extern GDE_Sound *func_1206C0(unsigned int signature);
extern float D_00382B48;
extern float D_00382B4C;
extern GDE_Sound *D_00382B54;

void func_167DA8(void)
{
    float c;
    float s;

    c = cosf(0.3351032f);
    s = sqrtf(1.0f - c * c);
    D_00382B48 = s;
    D_00382B4C = c;
    D_00382B54 = func_1206C0(0xE5BB22E4u);
}
