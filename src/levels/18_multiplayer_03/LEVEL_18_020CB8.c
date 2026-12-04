extern int func_021ED8(unsigned int row, int id);

int func_020CB8(char *item, void *other)
{
    return func_021ED8((unsigned int)other, *(int *)(item + 0xf8));
}
