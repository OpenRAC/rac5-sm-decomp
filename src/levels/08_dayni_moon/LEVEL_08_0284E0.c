/* USA LEVEL_08.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_025B08.c
   (LEVEL_16.REL 0x025B08), placed at 0x0284E0..+64. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_16:0x025B08 -- finds the entry with the given key among the four slots of a group and returns its value byte, or -1. */
extern char *D_0023CB2C;

int func_025B08(int index, int key)
{
    unsigned char *p;
    char *base;
    unsigned int i;

    base = D_0023CB2C + 0xCC4;
    p = (unsigned char *)(index * 0x20 + (int)base);

    for (i = 0; i < 4; i++) {
        if (*(int *)(p - 4) == key)
            return *p;
        p += 8;
    }
    return -1;
}
