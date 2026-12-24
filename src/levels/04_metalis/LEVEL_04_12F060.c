/* RAC5 role
 * Symbol: func_12F060
 * Name: Vector4Length
 * Kind: descriptive
 * Subsystem: Vector arithmetic
 * Confidence: high
 * Behavior: Returns the length of a vector of four floats: the square root of
 *   the sum of the four squares. The sum is single precision, the root is
 *   taken in double precision.
 * Evidence: The code adds the squares of the floats at 0x00 to 0x0C, w first,
 *   and passes them through sqrt. func_12F0B8 divides 1.0 by the result and
 *   scales the four floats by it, which normalises the vector.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x12F060, one placement
 */
/* LEVEL_04:0x12F060 -- normalises a four-component vector and re-emits it. */
extern double func_204500(float value);
extern double sqrt(double value);
extern float func_204210(double value);

float func_12F060(float *v)
{
    float sum = v[3] * v[3] + v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    double handle = sqrt(func_204500(sum));

    return func_204210(handle);
}
