extern int func_020E98(void *, char *, void *, void *, int, int, int, float);

unsigned char func_1920F0(void *unused, void *a, void *b, void *c, float distance)
{
    char scratch[32];
    return func_020E98(a, scratch, b, c, 0x28, 0, 0, distance);
}
