extern int func_01FBA0(void *, char *, void *, void *, int, int, int, float);

unsigned char func_15CDC0(void *unused, void *a, void *b, void *c, float distance)
{
    char scratch[32];
    return func_01FBA0(a, scratch, b, c, 0x28, 0, 0, distance);
}
