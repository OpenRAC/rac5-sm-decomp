extern int func_01EE70(int first, int second, unsigned int index, int fourth);

int func_01EF08(void *first, void *second, void *third)
{
    unsigned int i;
    for (i = 0; i < 3; i++) {
        if (func_01EE70((int)first, (int)second, i, (int)third)) {
            return 1;
        }
    }
    return 0;
}
