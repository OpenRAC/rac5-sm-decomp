typedef void (*MovieCompletion)(void *context);

extern void func_0208E8(char *, int, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_0209F0(char *a, int b, MovieCompletion completion, MovieCompletion secondary, void *context, int f, int g)
{
    func_0208E8(a, b, 0, completion, secondary, context, f, g);
}
