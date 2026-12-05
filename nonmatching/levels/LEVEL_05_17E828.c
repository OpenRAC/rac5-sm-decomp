/* USA LEVEL_05.REL:0x17E828 (92 bytes).
 * Pinned compiler and GNU EE assembler: 92/92 linked bytes,
 * 2 differing words, first at +0x40.
 * Reopen with the final X and Y stores on the second destination in retail order.
 */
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
