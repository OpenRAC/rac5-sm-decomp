extern int func_023E00(int first, int second, unsigned int index, int fourth);

int func_023E98(void *first, void *second, void *third)
{
    unsigned int i;
    for (i = 0; i < 3; i++) {
        if (func_023E00((int)first, (int)second, i, (int)third)) {
            return 1;
        }
    }
    return 0;
}
