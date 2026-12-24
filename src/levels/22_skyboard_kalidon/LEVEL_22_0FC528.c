/* RAC5 role
 * Symbol: func_0FC528
 * Name: Vector4Length
 * Kind: descriptive
 * Subsystem: Vector arithmetic
 * Confidence: high
 * Behavior: Returns the length of a vector of four floats: the square root of
 *   the sum of the four squares. The sum is single precision, the root is
 *   taken in double precision.
 * Evidence: The code adds the squares of the floats at 0x00 to 0x0C, w first,
 *   and passes them through sqrt. func_0FC580 divides 1.0 by the result and
 *   scales the four floats by it, which normalises the vector.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0FC528, one placement
 */
/* LEVEL_22:0x0FC528 -- sums the squares of four floats of the record and
   pushes the result through three chained helpers. */
extern double func_14A6F8(float value);
extern double sqrt(double value);
extern float func_14A408(double value);

float func_0FC528(void *a0)
{
    float a = *(float *)((char *)a0 + 0x0C);
    float b = *(float *)((char *)a0 + 0x00);
    float c = *(float *)((char *)a0 + 0x04);
    float d = *(float *)((char *)a0 + 0x08);
    double r;

    a = a * a;
    b = b * b;
    c = c * c;
    d = d * d;
    a = a + b;
    a = a + c;
    a = a + d;
    r = func_14A6F8(a);
    r = sqrt(r);
    return func_14A408(r);
}
