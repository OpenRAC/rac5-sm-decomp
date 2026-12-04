typedef void (*MovieCompletion)(void *context);

extern void func_0241C0(char *, int, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_0242C8(char *a, int b, MovieCompletion completion, MovieCompletion secondary, void *context, int f, int g)
{
    func_0241C0(a, b, 0, completion, secondary, context, f, g);
}
