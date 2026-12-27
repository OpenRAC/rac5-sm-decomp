/* RAC5 role
 * Symbol: func_184E10
 * Name: InitRotationAndSound
 * Kind: descriptive
 * Subsystem: Sound / Positional
 * Confidence: medium
 * Behavior: Caches the sine and cosine of 19.2 degrees and looks up the associated
 *   sound.
 * Evidence: The positive square root supplies the sine. The sound lookup uses key
 *   0xE5BB22E4, whose clip name is unknown.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x186180
 */
typedef struct GDE_Sound GDE_Sound;

extern float cosf(float x);
extern float sqrtf(float x);
extern GDE_Sound *func_12D068(unsigned int signature);
extern float D_003AB808;
extern float D_003AB80C;
extern GDE_Sound *D_003AB814;

void func_184E10(void)
{
    float c;
    float s;

    c = cosf(0.3351032f);
    s = sqrtf(1.0f - c * c);
    D_003AB808 = s;
    D_003AB80C = c;
    D_003AB814 = func_12D068(0xE5BB22E4u);
}
