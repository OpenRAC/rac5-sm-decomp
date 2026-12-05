extern int D_0021F6CC;
extern int MEMCARD_SetMultiplayerSave__Fb(int);

int func_131548(int a, int unused)
{
    int *p = (int *)D_0021F6CC;

    if (p == 0)
        return 0;
    p[48] = a;
    MEMCARD_SetMultiplayerSave__Fb(a == 1);
    return 1;
}
