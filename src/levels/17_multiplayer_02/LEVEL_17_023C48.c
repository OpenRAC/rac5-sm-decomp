typedef void (*MovieCompletion)(void *context);

extern void func_023B40(char *, int, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_023C48(char *a, int b, MovieCompletion completion, MovieCompletion secondary, void *context, int f, int g)
{
    func_023B40(a, b, 0, completion, secondary, context, f, g);
}
