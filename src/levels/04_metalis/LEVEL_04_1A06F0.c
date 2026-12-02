extern int func_021B80(void *, char *, void *, void *, int, int, int, float);

unsigned char func_1A06F0(void *unused, void *a, void *b, void *c, float distance)
{
    char scratch[32];
    return func_021B80(a, scratch, b, c, 0x28, 0, 0, distance);
}
