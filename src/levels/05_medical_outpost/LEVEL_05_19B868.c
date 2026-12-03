/* Forward the effect inputs when the key matches the active one. */
extern int D_002213DC;
extern int func_039890(float duration, int effect, int mode, const float *position,
                       const float *axis, void *object);

int func_19B868(float duration, int key, int effect, int mode, const float *position,
                const float *axis, void *object)
{
    if (key == D_002213DC) {
        return func_039890(duration, effect, mode, position, axis, object);
    }
    return 1;
}
