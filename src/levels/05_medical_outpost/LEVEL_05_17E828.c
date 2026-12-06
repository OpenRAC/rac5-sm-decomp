/* Compute the source position once, then copy it to both outputs. */
extern void func_07FBB8(float *out, void *source);

void func_17E828(float *first, float *second, void *source)
{
    float vector[3];
    float x, y, z;

    func_07FBB8(vector, source);
    x = vector[0];
    y = vector[1];
    z = vector[2];
    first[0] = x;
    first[1] = y;
    first[2] = z;
    second[1] = y;
    second[0] = x;
    second[2] = z;
}
