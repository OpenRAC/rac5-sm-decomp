extern char D_00220E40[];
extern int func_0390C8(void *context, float duration, int effect, int mode,
                       const float *position, const float *axis, void *object);

int func_039890(float duration, int effect, int mode, const float *position,
                const float *axis, void *object)
{
    return func_0390C8(D_00220E40, duration, effect, mode, position, axis, object);
}
