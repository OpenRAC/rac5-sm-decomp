/*
 * Exact isolated links at Dayni Moon 19D7B0 and Challax 16E1E8 (40 bytes each).
 * Reuse the accepted initializer after reviewing its translation unit boundary.
 */
/* Dayni Moon's initialization stores the byte code selected by the link record.
 * The accepted Challax routine at 0x16E1E8 performs the same update.
 */
struct Obj16E1E8 {
    char pad_00[0x54];
    char *p_54;
    char *p_58;
};

void func_19D7B0(struct Obj16E1E8 *o)
{
    char *s;
    char *q;

    s = o->p_54;
    q = o->p_58;
    if (*(int *)(s + 0x3C) != 0) {
        *(unsigned char *)(q + 0x90) = 9;
    } else {
        *(unsigned char *)(q + 0x90) = 10;
    }
}
