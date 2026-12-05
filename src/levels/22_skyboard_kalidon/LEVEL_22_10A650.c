extern int D_0016602C;
extern int MEMCARD_SetMultiplayerSave__Fb(int);

int func_10A650(int a, int unused)
{
    int *p = (int *)D_0016602C;

    if (p == 0)
        return 0;
    p[48] = a;
    MEMCARD_SetMultiplayerSave__Fb(a == 1);
    return 1;
}
