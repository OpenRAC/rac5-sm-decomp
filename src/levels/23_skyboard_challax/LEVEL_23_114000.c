/* RAC5 role
 * Symbol: func_114000
 * Name: Vector4Length
 * Kind: descriptive
 * Subsystem: Vector arithmetic
 * Confidence: high
 * Behavior: Returns the length of a vector of four floats: the square root of
 *   the sum of the four squares. The sum is single precision, the root is
 *   taken in double precision.
 * Evidence: The code adds the squares of the floats at 0x00 to 0x0C, w first,
 *   and passes them through sqrt. func_114058 divides 1.0 by the result and
 *   scales the four floats by it, which normalises the vector.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x114000, one placement
 */
typedef struct {
    float f00;
    float f04;
    float f08;
    float f0C;
} V;

extern double func_1BE780(float value);
extern float func_1BE490(double value);
extern double sqrt(double value);

float func_114000(V *p)
{
    float d = p->f0C * p->f0C + p->f00 * p->f00 + p->f04 * p->f04
        + p->f08 * p->f08;

    return func_1BE490(sqrt(func_1BE780(d)));
}
