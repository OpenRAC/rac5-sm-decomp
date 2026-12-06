extern int func_036520(char *record);

int func_036530(char *record)
{
    if (func_036520(record) != 0)
        return *(int *)(record + 0x540);
    return 0;
}
