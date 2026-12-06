/* FRONTEND:0x024140, 64 bytes. Software float-to-double conversion: unpacks the float argument into class, sign, exponent and fraction, then repacks it as a double with the fraction widened by 30 bits. */
struct OutWords { int a; unsigned int b; int c; unsigned int d; };
union FloatWord { float f; unsigned int u; };
void func_023FE0(float *, struct OutWords *);
double func_023FA0(int, unsigned int, int, unsigned long long);

double func_024140(float value)
{
    struct OutWords out;
    func_023FE0(&value, &out);
    return func_023FA0(out.a, out.b, out.c, (unsigned long long)out.d << 30);
}
