extern unsigned char memcard_region[];
extern void MEMCARD_SetMultiplayerSave__Fb(int enabled);

void func_01E647F8(void)
{
    memcard_region[0x1A] = 8;
    memcard_region[0x1B] = 2;
    MEMCARD_SetMultiplayerSave__Fb(1);
}
