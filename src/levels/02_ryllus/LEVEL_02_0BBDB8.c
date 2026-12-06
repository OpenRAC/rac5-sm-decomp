extern long long func_0ADC40(void);
extern void func_0BBBB0(void *);
extern void func_0BBD30(int channel, int mode, const char *text,
                        const char *secondary, void *arg4);

void func_0BBDB8(int mode, const char *text, const char *secondary, void *arg3)
{
    if (func_0ADC40())
        func_0BBBB0(0);
    else
        func_0BBD30(0, mode, text, secondary, arg3);
}
