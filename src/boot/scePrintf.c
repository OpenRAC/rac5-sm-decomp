/* scePrintf 0x01ED3360 -- kernel debug printf: disables interrupts around the formatted output to the console callback. */
typedef void *va_list;
#define va_start(AP, LASTARG) \
    (AP = ((va_list) __builtin_next_arg(LASTARG) - 0x38))

extern int DIntr(void);
extern int EIntr(void);
typedef int (*FormatOutput)(void *context, unsigned int *remaining, int ch);

extern int func_01ED25A8(FormatOutput, void *, unsigned int, const char *, void *);
extern int func_01ED32C0(void *context, unsigned int *remaining, int ch);

void scePrintf(const char *fmt, ...) {
    va_list ap;
    int ctx[2];
    int was;

    ctx[0] = 0;
    was = DIntr();
    va_start(ap, fmt);
    func_01ED25A8(func_01ED32C0, ctx, 0xFFFFFFFFu, fmt, ap);
    if (was != 0) EIntr();
}
