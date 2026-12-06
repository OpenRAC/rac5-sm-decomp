extern int func_0250D0(int first, int second, unsigned int index, int fourth);

int func_025168(void *first, void *second, void *third)
{
    unsigned int i;
    for (i = 0; i < 3; i++) {
        if (func_0250D0((int)first, (int)second, i, (int)third)) {
            return 1;
        }
    }
    return 0;
}
