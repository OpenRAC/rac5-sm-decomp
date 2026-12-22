/* RAC5 role
 * Symbol: func_21B4F8
 * Name: RandomBurstDelay
 * Kind: inferred
 * Subsystem: Effects / Vehicle damage
 * Confidence: medium
 * Behavior: Returns a random delay for a damage value: 150 minus 40 times
 *   the value, multiplied by a random factor from 0.7 to 1.3 and converted to
 *   an integer by func_233E00.
 * Evidence: The caller stores the result as the countdown to the next
 *   particle burst, so more damage gives shorter delays. func_233E00 converts
 *   a float to an unsigned integer.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x21B4F8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x21B4F8 */
extern int func_233E00(float x);
extern int rand(void);

int func_21B4F8(float x)
{
    float v = x / 3.0f;
    float a = v * -120.0f + 150.0f;
    float c = a * 0.7f;
    float b = a * 1.3f - c;
    float r;

    r = (float)rand() * 4.6566128730773926e-10f;
    return func_233E00(c + b * r);
}
