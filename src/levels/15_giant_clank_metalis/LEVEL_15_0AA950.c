extern int D_00155EE4;

/* Store a value that is 0 or 1, and report whether it was stored. */
int func_0AA950(unsigned int value)
{
    if (value >= 2u)
        return 0;
    D_00155EE4 = value;
    return 1;
}
