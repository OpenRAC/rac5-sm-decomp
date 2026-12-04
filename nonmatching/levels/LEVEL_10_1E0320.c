/* USA LEVEL 10_1E0320.
 * Pinned GNU EE and SN ld link 80 bytes with four differing words,
 * beginning at +0x0C. The accepted callers pass an integer handle, a count and a scale. Revisit the allocation of the two saved integer registers.
 */
extern int func_017798(int *handle, int count);
extern int func_1E0170(int handle, int index, float scale, int count);

void func_1E0320(int handle, int count, float scale)
{
    func_1E0170(handle, func_017798((int *)handle, count), scale, count);
}
