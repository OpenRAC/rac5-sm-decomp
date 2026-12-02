void func_01EBA0A8(float *values)
{
    float first = values[0];
    float third = values[2];
    float second = values[1];
    float fourth = values[3];

    values[2] = first - third;
    values[0] = first + third;
    values[3] = second - fourth;
    values[1] = second + fourth;
}
