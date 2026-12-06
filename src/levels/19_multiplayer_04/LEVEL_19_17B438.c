/* LEVEL_19:0x17B438 -- placement copy of LEVEL_01_1C4A70.c: stores the lookup result for the object's resource in its state byte. */
extern int func_0140D0(unsigned int *entry, unsigned int limit);

void func_17B438(char *object)
{
    *(unsigned char *)(object + 0x45) = func_0140D0((unsigned int *)(*(int *)(object + 0x54)), (unsigned int)(0xE));
}
