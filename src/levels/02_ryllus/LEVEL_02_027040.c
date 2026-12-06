typedef void (*MovieCompletion)(void *context);

extern void func_026F38(char *, int, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_027040(char *a, int b, MovieCompletion completion, MovieCompletion secondary, void *context, int f, int g)
{
    func_026F38(a, b, 0, completion, secondary, context, f, g);
}
