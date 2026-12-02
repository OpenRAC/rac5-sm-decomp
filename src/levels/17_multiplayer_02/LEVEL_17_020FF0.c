extern int func_022210(unsigned int row, int id);

int func_020FF0(char *item, void *other)
{
    return func_022210((unsigned int)other, *(int *)(item + 0xf8));
}
