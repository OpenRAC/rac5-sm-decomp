typedef void (*MovieCompletion)(void *context);

extern void func_024CE0(char *, int, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_024DE8(char *a, int b, MovieCompletion completion, MovieCompletion secondary, void *context, int f, int g)
{
    func_024CE0(a, b, 0, completion, secondary, context, f, g);
}
