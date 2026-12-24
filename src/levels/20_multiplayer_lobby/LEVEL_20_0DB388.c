/* RAC5 role
 * Symbol: func_0DB388
 * Name: Vector4Length
 * Kind: descriptive
 * Subsystem: Vector arithmetic
 * Confidence: high
 * Behavior: Returns the length of a vector of four floats: the square root of
 *   the sum of the four squares. The sum is single precision, the root is
 *   taken in double precision.
 * Evidence: The code adds the squares of the floats at 0x00 to 0x0C, w first,
 *   and passes them through sqrt. func_0DB3E0 divides 1.0 by the result and
 *   scales the four floats by it, which normalises the vector.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0DB388, one placement
 */
/* LEVEL_20:0DB388 -- the length of the vector (fields 0xC, 0x00, 0x04, 0x08),
   squared, handed to func_0F9510 then sqrt then func_0F9220. */
typedef struct {
    float f_00;
    float f_04;
    float f_08;
    float f_0C;
} Vec;

extern double func_0F9510(float value);
extern double sqrt(double value);
extern float func_0F9220(double value);

float func_0DB388(Vec *a0)
{
    return func_0F9220(sqrt(func_0F9510(
        a0->f_0C * a0->f_0C + a0->f_00 * a0->f_00 +
        a0->f_04 * a0->f_04 + a0->f_08 * a0->f_08)));
}
