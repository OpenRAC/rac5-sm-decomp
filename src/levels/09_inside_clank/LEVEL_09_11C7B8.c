/* RAC5 role
 * Symbol: func_11C7B8
 * Name: Vector4Length
 * Kind: descriptive
 * Subsystem: Vector arithmetic
 * Confidence: high
 * Behavior: Returns the length of a vector of four floats: the square root of
 *   the sum of the four squares. The sum is single precision, the root is
 *   taken in double precision.
 * Evidence: The code adds the squares of the floats at 0x00 to 0x0C, w first,
 *   and passes them through sqrt. func_11C810 divides 1.0 by the result and
 *   scales the four floats by it, which normalises the vector.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x11C7B8, one placement
 */
/* LEVEL_09.REL:0x11C7B8 -- takes the squared length of the four floats at
   +0x0..+0xC and feeds it through func_1D51A8, the erased sqrt and
   func_1D4EB8 in turn. */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

extern double func_1D51A8(float value);
extern double sqrt(double value);
extern float func_1D4EB8(double value);

float func_11C7B8(Vec4 *a0)
{
    float len = a0->w * a0->w + a0->x * a0->x + a0->y * a0->y + a0->z * a0->z;

    return func_1D4EB8(sqrt(func_1D51A8(len)));
}
