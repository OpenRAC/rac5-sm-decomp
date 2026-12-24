/* RAC5 role
 * Symbol: func_119998
 * Name: Vector4Length
 * Kind: descriptive
 * Subsystem: Vector arithmetic
 * Confidence: high
 * Behavior: Returns the length of a vector of four floats: the square root of
 *   the sum of the four squares. The sum is single precision, the root is
 *   taken in double precision.
 * Evidence: The code adds the squares of the floats at 0x00 to 0x0C, w first,
 *   and passes them through sqrt. func_1199F0 divides 1.0 by the result and
 *   scales the four floats by it, which normalises the vector.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x119998, one placement
 */
/* LEVEL_06.REL:0x119998 -- squares the four components, sums them and routes
   the result through the erased helper into the level hook. */
typedef struct {
    float f_00;
    float f_04;
    float f_08;
    float f_0C;
} Vec;

extern double func_1DA288(float value);
extern double sqrt(double value);
extern float func_1D9F98(double value);

float func_119998(Vec *a0)
{
    return func_1D9F98(sqrt(func_1DA288(
        a0->f_0C * a0->f_0C + a0->f_00 * a0->f_00
        + a0->f_04 * a0->f_04 + a0->f_08 * a0->f_08)));
}
