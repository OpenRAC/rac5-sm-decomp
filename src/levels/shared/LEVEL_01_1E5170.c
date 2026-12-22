/* RAC5 role
 * Symbol: func_1E5170
 * Name: PrepareParticleSettings
 * Kind: inferred
 * Subsystem: Particles / Settings
 * Confidence: medium
 * Behavior: Computes the derived values of a settings record. It stores the
 *   inverse of the lifetime, two value ranges scaled for the result of rand,
 *   one difference, a fade factor that is limited to 100, the red, green and
 *   blue bits of the colour and its alpha as a float. The second argument is
 *   not used.
 * Evidence: The factor is exactly 1/2147483648, the scale of rand. An
 *   accepted initializer fills the same record with 12, 0.5, 0.8, 0.3 and the
 *   colour 0xFF909090. The names of the fields follow from the arithmetic and
 *   are not confirmed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1E5170, LEVEL_02.REL + 0x1F9E08,
 *   LEVEL_03.REL + 0x1FC100 and 11 more placements of this source; 14 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1E5170 */
typedef struct {
    float lifetime_00;
    float min_04;
    float max_08;
    float fadeStart_0C;
    float f_10;
    float f_14;
    unsigned int color_18;
    float min_1C;
    float max_20;
    char pad_24[4];
    float invLifetime_28;
    float randScale_2C;
    float f_30;
    float fadeRate_34;
    unsigned int rgb_38;
    float alpha_3C;
    float randScale_40;
} ParticleSettings;

void func_1E5170(ParticleSettings *s, unsigned int material)
{
    float rate;

    s->invLifetime_28 = 1.0f / s->lifetime_00;
    s->randScale_2C = (s->max_08 - s->min_04) * 4.656613e-10f;
    s->f_30 = s->f_10 - s->f_14;
    if (s->fadeStart_0C > 0.99f)
        rate = 100.0f;
    else
        rate = 1.0f / (1.0f - s->fadeStart_0C);
    s->fadeRate_34 = rate;
    s->rgb_38 = s->color_18 & 0xFFFFFF;
    s->alpha_3C = (float)((s->color_18 >> 24) & 0xFF);
    s->randScale_40 = (s->max_20 - s->min_1C) * 4.656613e-10f;
}
