/* RAC5 role
 * Symbol: func_1F1188
 * Name: RandomBurstDelay
 * Kind: inferred
 * Subsystem: Effects / Vehicle damage
 * Confidence: medium
 * Behavior: Returns a random delay for a damage value: 150 minus 40 times
 *   the value, multiplied by a random factor from 0.7 to 1.3 and converted to
 *   an integer by func_204438.
 * Evidence: The caller stores the result as the countdown to the next
 *   particle burst, so more damage gives shorter delays. func_204438 converts
 *   a float to an unsigned integer.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1F2640
 */

/* LEVEL_04.REL:0x1F2640 */
extern int func_204438(float x);
extern int rand(void);

int func_1F1188(float x)
{
    float v = x / 3.0f;
    float a = v * -100.0f + 125.0f;
    float c = a * 0.7f;
    float b = a * 1.3f - c;
    float r;

    r = (float)rand() * 4.6566128730773926e-10f;
    return func_204438(c + b * r);
}
