typedef void (*MovieCompletion)(void *context);

extern void func_026C28(char *, int, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_026D30(char *a, int b, MovieCompletion completion, MovieCompletion secondary, void *context, int f, int g)
{
    func_026C28(a, b, 0, completion, secondary, context, f, g);
}
