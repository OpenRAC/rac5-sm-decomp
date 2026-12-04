/* USA boot 0x01EB05B0. The callers do the angle reduction.
 * sdk991111 with pinned. 1012/1012 linked bytes.
 * First differing word at +0x14C. Recover branch-likely scheduling for the shared complement and the sine polynomial operand order.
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
    float power;
    float result;

    if (x < 2.0e-9f)
        return 0.0f;
    square = x * x;
    power = square * x;
    result = x + power * -0.166666567325592f;
    power = square * power;
    result += power * 0.00833220779895782f;
    power *= square;
    return result - power * 0.000195168948266655f;
}

float radcos_no_clamp(float angle)
{
    if (angle <= 3.1415927410125732f) {
        float complement;

        if (angle <= 1.5707963705062866f) {
            if (angle <= 0.7853981852531433f)
                return small_cosine(angle);
            return small_sine(1.5707963705062866f - angle);
        }
        complement = 3.1415927410125732f - angle;
        if (angle <= 2.356194496154785f)
            return -small_sine(angle - complement);
        return -small_cosine(complement);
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
