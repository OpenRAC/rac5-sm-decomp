typedef void (*MovieCompletion)(void *context);

extern void func_024E28(int id, int mode, MovieCompletion completion,
                        MovieCompletion secondary, void *context, int resume, int flags);
extern void func_17E320(void *context) __asm__("D_0017E320");

void func_17E2E8(void *context)
{
    func_024E28(7, 1, func_17E320, 0, context, -1, 1);
}
