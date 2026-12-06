extern long long func_0ADC40(void);
extern void func_0BBBB0(void *);
extern void func_0BBE30(int channel, int mode, int x, int y, const char *text,
                        const char *secondary, void *arg6);

void func_0BBD30(int channel, int mode, const char *text, const char *secondary, void *arg4)
{
    if (func_0ADC40())
        func_0BBBB0(0);
    else
        func_0BBE30(channel, mode, 0xEF, 0x87, text, secondary, arg4);
}
