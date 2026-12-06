/* LEVEL_08:0x1F8058 -- placement copy of LEVEL_01_1C4A70.c: stores the lookup result for the object's resource in its state byte. */
extern int func_0152F0(unsigned int *entry, unsigned int limit);

void func_1F8058(char *object)
{
    *(unsigned char *)(object + 0x45) = func_0152F0((unsigned int *)(*(int *)(object + 0x54)), (unsigned int)(0xE));
}
