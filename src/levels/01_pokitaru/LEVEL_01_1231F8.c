/* RAC5 role
 * Symbol: func_1231F8
 * Name: Vector4Length
 * Kind: descriptive
 * Subsystem: Vector arithmetic
 * Confidence: high
 * Behavior: Returns the length of a vector of four floats: the square root of
 *   the sum of the four squares. The sum is single precision, the root is
 *   taken in double precision.
 * Evidence: The code adds the squares of the floats at 0x00 to 0x0C, w first,
 *   and passes them through sqrt. func_123250 divides 1.0 by the result and
 *   scales the four floats by it, which normalises the vector.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1231F8, one placement
 */
typedef struct {
    float f00;
    float f04;
    float f08;
    float f0C;
} V;

extern double func_1EB340(float value);
extern double sqrt(double value);
extern float func_1EB050(double value);

float func_1231F8(V *a0)
{
    float a = a0->f00 * a0->f00;
    float b = a0->f04 * a0->f04;
    float c = a0->f08 * a0->f08;
    float d = a0->f0C * a0->f0C;
    float s = d + a;

    s = s + b;
    s = s + c;
    return func_1EB050(sqrt(func_1EB340(s)));
}
