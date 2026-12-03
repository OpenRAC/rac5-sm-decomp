int func_01E7BBE0(const void *left, const void *right)
{
    unsigned int a = *(const unsigned int *)left;
    unsigned int b = *(const unsigned int *)right;

    if (a < b)
        return -1;
    return b < a;
}
