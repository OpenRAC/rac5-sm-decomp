typedef struct {
    char pad_00[0xE4];
    const float *values;
    float inverse_first;
    char pad_EC[0x28];
    float inverse_second;
} Projection;

void func_11D580(void *object, void *parameters)
{
    Projection *projection = object;
    const float *values = parameters;

    projection->values = values;
    projection->inverse_first = 1.0f / values[0];
    projection->inverse_second = 1.0f / values[1];
}
