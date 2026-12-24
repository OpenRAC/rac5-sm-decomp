/* RAC5 role
 * Symbol: func_119150
 * Name: Vector4Length
 * Kind: descriptive
 * Subsystem: Vector arithmetic
 * Confidence: high
 * Behavior: Returns the length of a vector of four floats: the square root of
 *   the sum of the four squares. The sum is single precision, the root is
 *   taken in double precision.
 * Evidence: The code adds the squares of the floats at 0x00 to 0x0C, w first,
 *   and passes them through sqrt. func_1191A8 divides 1.0 by the result and
 *   scales the four floats by it, which normalises the vector.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x119150, one placement
 */
/* LEVEL_24:119150 -- sum of the four squares of the record, then the three
   erased calls in a row. */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} V4;

extern double func_1BC018(float value);
extern double sqrt(double value);
extern float func_1BBD28(double value);

float func_119150(V4 *a0)
{
    float s = a0->w*a0->w + a0->x*a0->x + a0->y*a0->y + a0->z*a0->z;

    return func_1BBD28(sqrt(func_1BC018(s)));
}
