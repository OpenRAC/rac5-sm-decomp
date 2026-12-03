void func_108AD0(void *object)
{
    float *values = (float *)((unsigned char *)object + 0x14);
    float height = values[3] - values[5];

    values[3] = height;
    if (height < 1.0f)
        values[3] = height + 1.0f;
}
