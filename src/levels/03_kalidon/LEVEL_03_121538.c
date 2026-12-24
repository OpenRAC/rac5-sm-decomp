/* RAC5 role
 * Symbol: func_121538
 * Name: Vector4Length
 * Kind: descriptive
 * Subsystem: Vector arithmetic
 * Confidence: high
 * Behavior: Returns the length of a vector of four floats: the square root of
 *   the sum of the four squares. The sum is single precision, the root is
 *   taken in double precision.
 * Evidence: The code adds the squares of the floats at 0x00 to 0x0C, w first,
 *   and passes them through sqrt. func_121590 divides 1.0 by the result and
 *   scales the four floats by it, which normalises the vector.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x121538, one placement
 */
/* LEVEL_03.REL:0x121538 -- measures the four floats of the frame, then
   hands the squared length down the two engine stages. */
extern double func_2039D0(float value);
extern double sqrt(double value);
extern float func_2036E0(double value);

float func_121538(float *a0)
{
    double p;

    p = func_2039D0(a0[3] * a0[3] + a0[0] * a0[0] + a0[1] * a0[1]
                    + a0[2] * a0[2]);
    p = sqrt(p);
    return func_2036E0(p);
}
