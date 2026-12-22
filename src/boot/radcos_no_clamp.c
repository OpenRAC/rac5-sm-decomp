/* RAC5 role
 * Symbol: radcos_no_clamp
 * Name: radcos_no_clamp
 * Kind: recovered
 * Subsystem: RAD math / Trigonometry
 * Confidence: high
 * Behavior: Returns the cosine of an angle that the caller has already reduced
 *   to 0 up to two pi. Splits the circle at odd multiples of pi/4 and uses a
 *   short cosine or sine series on the remainder; an argument below 2.0e-9
 *   takes the limit value.
 * Evidence: The boot symbol table names this address. The constants are pi, its
 *   multiples and the leading series coefficients, slightly adjusted in the
 *   sine terms.
 * Scope: SCUS_976.15, BOOT 0x01EB05B0, one placement
 */

/* USA boot 0x01EB05B0, 1012 bytes. Each sine power has its own variable. The
 * body has no relocation.
 */
static inline float small_cosine(float x)
{
    float square;
    float fourth;

    if (x < 2.0e-9f)
        return 1.0f;
    square = x * x;
    fourth = square * square;
    return (1.0f - square * 0.5f)
        + fourth * 0.0416666679084301f
        + (square * fourth) * -0.00138888892251998f
        + (fourth * fourth) * 0.0000248015876422869f;
}

static inline float small_sine(float x)
{
    float square;
    float cube;
    float fifth;
    float seventh;

    if (x < 2.0e-9f)
        return 0.0f;
    square = x * x;
    cube = square * x;
    fifth = square * cube;
    seventh = fifth * square;
    return x + cube * -0.166666567325592f + fifth * 0.00833220779895782f - seventh * 0.000195168948266655f;
}

float radcos_no_clamp(float angle)
{
    if (angle <= 3.1415927410125732f) {
        if (angle <= 1.5707963705062866f) {
            if (angle <= 0.7853981852531433f)
                return small_cosine(angle);
            return small_sine(1.5707963705062866f - angle);
        }
        if (angle <= 2.356194496154785f)
            return -small_sine(angle - 1.5707963705062866f);
        return -small_cosine(3.1415927410125732f - angle);
    }
    if (angle <= 4.7123889923095703f) {
        if (angle <= 3.9269907474517822f)
            return -small_cosine(angle - 3.1415927410125732f);
        return -small_sine(4.7123889923095703f - angle);
    }
    if (angle <= 5.4977869987487793f)
        return small_sine(angle - 4.7123889923095703f);
    return small_cosine(6.2831854820251465f - angle);
}
