extern int func_021F00(void *, char *, void *, void *, int, int, int, float);

unsigned char func_195400(void *unused, void *a, void *b, void *c, float distance)
{
    char scratch[32];
    return func_021F00(a, scratch, b, c, 0x28, 0, 0, distance);
}
