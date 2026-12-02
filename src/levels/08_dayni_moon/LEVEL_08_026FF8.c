typedef void (*MovieCompletion)(void *context);

extern void func_026EF0(char *, int, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_026FF8(char *a, int b, MovieCompletion completion, MovieCompletion secondary, void *context, int f, int g)
{
    func_026EF0(a, b, 0, completion, secondary, context, f, g);
}
