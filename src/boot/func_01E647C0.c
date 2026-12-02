extern unsigned char memcard_region[];
extern void MEMCARD_SetMultiplayerSave__Fb(int enabled);

void func_01E647C0(unsigned int slot)
{
    memcard_region[0x1A] = slot + 3;
    memcard_region[0x1B] = 2;
    MEMCARD_SetMultiplayerSave__Fb(0);
}
