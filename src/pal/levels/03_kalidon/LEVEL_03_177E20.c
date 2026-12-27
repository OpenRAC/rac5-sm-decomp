/* RAC5 role
 * Symbol: func_177E20
 * Name: InitRotationAndSound
 * Kind: descriptive
 * Subsystem: Sound / Positional
 * Confidence: medium
 * Behavior: Caches the sine and cosine of 19.2 degrees and looks up the associated
 *   sound.
 * Evidence: The positive square root supplies the sine. The sound lookup uses key
 *   0xE5BB22E4, whose clip name is unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x179190
 */
typedef struct GDE_Sound GDE_Sound;

extern float cosf(float x);
extern float sqrtf(float x);
extern GDE_Sound *func_1282D0(unsigned int signature);
extern float D_003B0D38;
extern float D_003B0D3C;
extern GDE_Sound *D_003B0D44;

void func_177E20(void)
{
    float c;
    float s;

    c = cosf(0.3351032f);
    s = sqrtf(1.0f - c * c);
    D_003B0D38 = s;
    D_003B0D3C = c;
    D_003B0D44 = func_1282D0(0xE5BB22E4u);
}
