/* RAC5 role
 * Symbol: func_17A3D8
 * Name: InitRotationAndSound
 * Kind: descriptive
 * Subsystem: Sound / Positional
 * Confidence: medium
 * Behavior: Caches the sine and cosine of 19.2 degrees and looks up the associated
 *   sound.
 * Evidence: The positive square root supplies the sine. The sound lookup uses key
 *   0xE5BB22E4, whose clip name is unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x17B748
 */
typedef struct GDE_Sound GDE_Sound;

extern float cosf(float x);
extern float sqrtf(float x);
extern GDE_Sound *func_127EC8(unsigned int signature);
extern float D_0039F2F0;
extern float D_0039F2F4;
extern GDE_Sound *D_0039F2FC;

void func_17A3D8(void)
{
    float c;
    float s;

    c = cosf(0.3351032f);
    s = sqrtf(1.0f - c * c);
    D_0039F2F0 = s;
    D_0039F2F4 = c;
    D_0039F2FC = func_127EC8(0xE5BB22E4u);
}
