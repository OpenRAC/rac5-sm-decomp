/* Resolve the record index, then update the handle with the requested scale. */
extern int func_017798(int *handle, int count);
extern int func_1E0170(int handle, int index, float scale, int count);

void func_1E0320(int handle, int count, float scale)
{
    func_1E0170(handle, func_017798((int *)handle, count), scale, count);
}
