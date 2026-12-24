/* RAC5 role
 * Symbol: func_1191A8
 * Name: NormalizeVector4
 * Kind: descriptive
 * Subsystem: Vector arithmetic
 * Confidence: high
 * Behavior: Scales a vector of four floats in place so that its length
 *   becomes 1. A vector of length 0 is not handled.
 * Evidence: func_119150 returns the length of the vector; its inverse
 *   multiplies each of the four floats at 0x00 to 0x0C.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1191A8, one placement
 */
typedef struct {
    float f00;
    float f04;
    float f08;
    float f0C;
} V4;

extern float func_119150(V4 *a0);

void func_1191A8(V4 *a0)
{
    float s = 1.0f / func_119150(a0);

    a0->f0C = a0->f0C * s;
    a0->f00 = a0->f00 * s;
    a0->f04 = a0->f04 * s;
    a0->f08 = a0->f08 * s;
}
