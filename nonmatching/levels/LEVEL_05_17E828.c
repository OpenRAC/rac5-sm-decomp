/* USA LEVEL 05_17E828.
 * Pinned GNU EE and SN ld link 92 bytes with four differing words,
 * beginning at +0x28. The typed midpoint helper takes a float output vector and a source pointer. Revisit the order of the loads and the first two stores.
 */
extern void func_07FBB8(float *out, void *source);

void func_17E828(float *first, float *second, void *source)
{
    float vector[3];
    float x, y, z;

    func_07FBB8(vector, source);
    x = vector[0];
    z = vector[2];
    y = vector[1];
    first[0] = x;
    first[1] = y;
    first[2] = z;
    second[0] = x;
    second[1] = y;
    second[2] = z;
}
