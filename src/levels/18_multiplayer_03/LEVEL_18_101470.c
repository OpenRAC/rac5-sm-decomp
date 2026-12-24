/* RAC5 role
 * Symbol: func_101470
 * Name: Vector4Length
 * Kind: descriptive
 * Subsystem: Vector arithmetic
 * Confidence: high
 * Behavior: Returns the length of a vector of four floats: the square root of
 *   the sum of the four squares. The sum is single precision, the root is
 *   taken in double precision.
 * Evidence: The code adds the squares of the floats at 0x00 to 0x0C, w first,
 *   and passes them through sqrt. func_1014C8 divides 1.0 by the result and
 *   scales the four floats by it, which normalises the vector.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x101470, one placement
 */
/* LEVEL_18.REL:0x101470 -- takes the squared length of the four floats at
   +0x0..+0xC and feeds it through func_198280, the erased sqrt and
   func_197F90 in turn. */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

extern double func_198280(float value);
extern double sqrt(double value);
extern float func_197F90(double value);

float func_101470(Vec4 *a0)
{
    float len = a0->w * a0->w + a0->x * a0->x + a0->y * a0->y + a0->z * a0->z;

    return func_197F90(sqrt(func_198280(len)));
}
