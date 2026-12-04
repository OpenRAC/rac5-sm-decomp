typedef struct {
    unsigned char pad_00[0x38];
    float position[3];
} Trail;

void func_1D5FF0(void *source, void *destination)
{
    const Trail *trail = source;
    const float *position = trail->position;
    float *out = destination;

    out[0] = position[0];
    out[1] = position[1];
    out[2] = position[2];
}
