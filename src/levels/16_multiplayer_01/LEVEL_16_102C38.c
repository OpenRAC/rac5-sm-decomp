/* RAC5 role
 * Symbol: func_102C38
 * Name: Vector4Length
 * Kind: descriptive
 * Subsystem: Vector arithmetic
 * Confidence: high
 * Behavior: Returns the length of a vector of four floats: the square root of
 *   the sum of the four squares. The sum is single precision, the root is
 *   taken in double precision.
 * Evidence: The code adds the squares of the floats at 0x00 to 0x0C, w first,
 *   and passes them through sqrt. func_102C90 divides 1.0 by the result and
 *   scales the four floats by it, which normalises the vector.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x102C38, one placement
 */
/* LEVEL_16.REL:0x102C38 -- the length of the four-word vector, squared here,
   then pushed through the three chained routines that close the frame. */
typedef struct {
    float f_00;
    float f_04;
    float f_08;
    float f_0C;
} Vec;

extern double func_196DE0(float value);
extern double sqrt(double value);
extern float func_196AF0(double value);

float func_102C38(Vec *a0)
{
    float d = a0->f_0C * a0->f_0C;
    float a = a0->f_00 * a0->f_00;
    float b = a0->f_04 * a0->f_04;
    float c = a0->f_08 * a0->f_08;
    float s = d + a + b + c;

    return func_196AF0(sqrt(func_196DE0(s)));
}
