typedef void (*MovieCompletion)(void *context);

extern void func_025F40(char *, int, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_026048(char *a, int b, MovieCompletion completion, MovieCompletion secondary, void *context, int f, int g)
{
    func_025F40(a, b, 0, completion, secondary, context, f, g);
}
