extern int func_01F590(unsigned int row, int id);

int func_01E490(char *item, void *other)
{
    return func_01F590((unsigned int)other, *(int *)(item + 0xf8));
}
