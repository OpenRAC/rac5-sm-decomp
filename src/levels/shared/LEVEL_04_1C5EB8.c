/* Test whether the current actor state belongs to a supported range. */
typedef struct {
    unsigned char pad00[0x45];
    unsigned char state;
} Obj;

int func_1C5EB8(Obj *obj)
{
    int state = obj->state;

    if (state < 9)
        goto supported;
    if (state < 14)
        goto unsupported;
    if (state >= 27)
        goto supported;
    if (state < 22)
        goto supported;

unsupported:
    return 0;
supported:
    return 1;
}
