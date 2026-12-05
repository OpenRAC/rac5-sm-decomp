extern int D_001D7CCC;
extern int MEMCARD_SetMultiplayerSave__Fb(int);

int func_128C80(int a, int unused)
{
    int *p = (int *)D_001D7CCC;

    if (p == 0)
        return 0;
    p[48] = a;
    MEMCARD_SetMultiplayerSave__Fb(a == 1);
    return 1;
}
