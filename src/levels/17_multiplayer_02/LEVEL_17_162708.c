extern int func_162FC8(void *actor);
extern void func_162D10(char *);

void func_162708(char *record)
{
    if (func_162FC8(record) == 0) {
        func_162D10(record);
        **(int **)(record + 0x54) = 0;
    }
}
