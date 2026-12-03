typedef struct {
    unsigned char initialized;
    unsigned char valid;
} State;

extern State D_0021C550;

int func_0133A8(void)
{
    struct { unsigned char ready; } result;

    result.ready = 0;
    if (D_0021C550.valid)
        result.ready = D_0021C550.initialized == 0;
    return result.ready;
}
