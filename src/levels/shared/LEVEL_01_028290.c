extern int func_0282D8(void);
extern unsigned char *D_001F3FAC;
typedef struct { unsigned char value; } SelectorResult;

int func_028290(void)
{
    SelectorResult result;
    result.value = 0;
    if (func_0282D8() == 0) {
        result.value = *(unsigned int *)(D_001F3FAC + 0x1c78) != 0;
    }
    return result.value;
}
