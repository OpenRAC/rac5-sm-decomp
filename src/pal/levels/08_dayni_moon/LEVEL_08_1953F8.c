/* RAC5 role
 * Symbol: func_1953F8
 * Name: InitRotationAndSound
 * Kind: descriptive
 * Subsystem: Sound / Positional
 * Confidence: medium
 * Behavior: Caches the sine and cosine of 19.2 degrees and looks up the associated
 *   sound.
 * Evidence: The positive square root supplies the sine. The sound lookup uses key
 *   0xE5BB22E4, whose clip name is unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x196768
 */
typedef struct GDE_Sound GDE_Sound;

extern float cosf(float x);
extern float sqrtf(float x);
extern GDE_Sound *func_13B5A0(unsigned int signature);
extern float D_003E6C78;
extern float D_003E6C7C;
extern GDE_Sound *D_003E6C84;

void func_1953F8(void)
{
    float c;
    float s;

    c = cosf(0.3351032f);
    s = sqrtf(1.0f - c * c);
    D_003E6C78 = s;
    D_003E6C7C = c;
    D_003E6C84 = func_13B5A0(0xE5BB22E4u);
}
