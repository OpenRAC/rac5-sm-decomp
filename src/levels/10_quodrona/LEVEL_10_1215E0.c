/* RAC5 role
 * Symbol: func_1215E0
 * Name: Vector4Length
 * Kind: descriptive
 * Subsystem: Vector arithmetic
 * Confidence: high
 * Behavior: Returns the length of a vector of four floats: the square root of
 *   the sum of the four squares. The sum is single precision, the root is
 *   taken in double precision.
 * Evidence: The code adds the squares of the floats at 0x00 to 0x0C, w first,
 *   and passes them through sqrt. func_121638 divides 1.0 by the result and
 *   scales the four floats by it, which normalises the vector.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1215E0, one placement
 */
/* LEVEL_10:1215E0 -- squares the record's four components, sums them in the
   order w,x,y,z and passes the norm through two conversions. */
extern double func_1F4398(float value);
extern double sqrt(double value);
extern float func_1F40A8(double value);

float func_1215E0(float *a0)
{
    float s = a0[3] * a0[3] + a0[0] * a0[0] + a0[1] * a0[1] + a0[2] * a0[2];

    return func_1F40A8(sqrt(func_1F4398(s)));
}
