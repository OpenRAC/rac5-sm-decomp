extern int D_00201264;

/* Store a value that is 0 or 1, and report whether it was stored. */
int func_0CA308(unsigned int value)
{
    if (value >= 2u)
        return 0;
    D_00201264 = value;
    return 1;
}
