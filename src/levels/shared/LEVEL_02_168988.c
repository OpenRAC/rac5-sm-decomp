extern float fabsf(float value);

int func_168988(const void *left, const void *right)
{
    float a = fabsf(*(const float *)left);
    float b = fabsf(*(const float *)right);

    if (a < b)
        return -1;
    if (b < a)
        return 1;
    return 0;
}
