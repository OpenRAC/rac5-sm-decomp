/* USA LEVEL_07.REL copy of the accepted LEVEL_06.REL source src/levels/06_challax/LEVEL_06_17DDB8.c
   (LEVEL_06.REL 0x17DDB8), placed at 0x197530..+100. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_06:0x17DDB8 -- walks eight bytes of a record, invoking a handler with each byte that is not the 0xFF sentinel. */
struct Obj {
    char pad_00[0x54];
    unsigned char *p_54;
};

void func_018A20(int a0, int a1);

void func_17DDB8(struct Obj *a0)
{
    unsigned char *p;
    unsigned int count;

    p = a0->p_54 + 0x21;
    for (count = 0; count < 8; count++, p++) {
        if (*p != 0xFF)
            func_018A20(*p, 0);
    }
}
