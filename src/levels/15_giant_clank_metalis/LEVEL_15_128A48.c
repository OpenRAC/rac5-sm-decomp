/* Computes the two projected weights used by the color fade. */
void func_128A48(float *out, float a, float b)
{
    float bb = b * b;
    float x = 1.0f - a;
    float b1 = b - 1.0f;
    float xb = x * b;
    float x1 = x - 1.0f;
    float xx = x * x;
    float y = 1.0f - x;
    float denom = (xb * x1) * b1;
    float first = (xx + xb) + bb;
    float second = y - b;
    float inv = 1.0f / denom;

    out[1] = second * inv;
    out[0] = (first - 1.0f) * inv;
}
