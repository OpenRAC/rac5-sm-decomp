/* RAC5 role
 * Symbol: func_1E92F40
 * Name: PitchRatioToOffset
 * Kind: descriptive
 * Subsystem: Sound / Positional sounds
 * Confidence: high
 * Behavior: Converts a pitch ratio to a rounded driver pitch offset: 127 units
 *   for each doubling of the ratio raised to the twelfth power. A ratio of
 *   exactly 1 gives 0.
 * Evidence: SND_PlayPositionalSound__FP14SND_PositionalUi and func_1E92B40 call
 *   this body. It divides the logarithm of the power by the logarithm of 2.
 * Scope: SCUS_976.15, BOOT 0x01E92F40, one placement
 */

/* USA boot 0x01E92F40, 124 bytes. powf and logf are the library functions.
 */
extern float powf(float, float);
extern float logf(float);

int func_1E92F40(float ratio)
{
    int offset = 0;

    if (ratio != 1.0f)
        offset = (int)(logf(powf(ratio, 12.0f)) / 0.69314718f * 127.0f + 0.5f);
    return offset;
}
