/* RAC5 role
 * Symbol: func_1294D8
 * Name: Vector4Length
 * Kind: descriptive
 * Subsystem: Vector arithmetic
 * Confidence: high
 * Behavior: Returns the length of a vector of four floats: the square root of
 *   the sum of the four squares. The sum is single precision, the root is
 *   taken in double precision.
 * Evidence: The code adds the squares of the floats at 0x00 to 0x0C, w first,
 *   and passes them through sqrt. func_129530 divides 1.0 by the result and
 *   scales the four floats by it, which normalises the vector.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1294D8, one placement
 */
/* LEVEL_02:0x1294D8 -- for the four floats of the record this hands the
   squared norm to func_1FFFD8, whose result goes through the erased
   routine sqrt and into func_1FFCE8. */
extern double func_1FFFD8(float value);
extern double sqrt(double value);
extern float func_1FFCE8(double value);

float func_1294D8(float *a0)
{
    float x = a0[3] * a0[3] + a0[0] * a0[0] + a0[1] * a0[1] + a0[2] * a0[2];

    return func_1FFCE8(sqrt(func_1FFFD8(x)));
}
