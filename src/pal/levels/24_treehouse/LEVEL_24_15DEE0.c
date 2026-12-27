/* RAC5 role
 * Symbol: func_15DEE0
 * Name: InitRotationAndSound
 * Kind: descriptive
 * Subsystem: Sound / Positional
 * Confidence: medium
 * Behavior: Caches the sine and cosine of 19.2 degrees and looks up the associated
 *   sound.
 * Evidence: The positive square root supplies the sine. The sound lookup uses key
 *   0xE5BB22E4, whose clip name is unknown.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x15F1D0
 */
typedef struct GDE_Sound GDE_Sound;

extern float cosf(float x);
extern float sqrtf(float x);
extern GDE_Sound *func_11FB68(unsigned int signature);
extern float D_0035FED8;
extern float D_0035FEDC;
extern GDE_Sound *D_0035FEE4;

void func_15DEE0(void)
{
    float c;
    float s;

    c = cosf(0.3351032f);
    s = sqrtf(1.0f - c * c);
    D_0035FED8 = s;
    D_0035FEDC = c;
    D_0035FEE4 = func_11FB68(0xE5BB22E4u);
}
