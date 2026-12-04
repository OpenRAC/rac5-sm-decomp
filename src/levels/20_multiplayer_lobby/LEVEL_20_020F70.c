typedef void (*MovieCompletion)(void *context);

extern void func_020E68(char *, int, int, MovieCompletion, MovieCompletion, void *, int, int);

void func_020F70(char *a, int b, MovieCompletion completion, MovieCompletion secondary, void *context, int f, int g)
{
    func_020E68(a, b, 0, completion, secondary, context, f, g);
}
