extern int func_021B18(int first, int second, unsigned int index, int fourth);

int func_021BB0(void *first, void *second, void *third)
{
    unsigned int i;
    for (i = 0; i < 3; i++) {
        if (func_021B18((int)first, (int)second, i, (int)third)) {
            return 1;
        }
    }
    return 0;
}
