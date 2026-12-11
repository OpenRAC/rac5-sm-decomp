/* FRONTEND:0x024140, 64 bytes. Software float-to-double conversion: unpacks the float argument into class, sign, exponent and fraction, then repacks it as a double with the fraction widened by 30 bits. */
struct OutWords {
    int class;
    unsigned int sign;
    int normal_exp;
    unsigned int fraction;
};

typedef enum {
    CLASS_SNAN,
    CLASS_QNAN,
    CLASS_ZERO,
    CLASS_NUMBER,
    CLASS_INFINITY
} fp_class_type;
void func_023FE0(float *, struct OutWords *);
double func_023FA0(fp_class_type, unsigned int, int, unsigned long long);

double func_024140(float value)
{
    struct OutWords out;
    func_023FE0(&value, &out);
    return func_023FA0((fp_class_type)out.class, out.sign, out.normal_exp, (unsigned long long)out.fraction << 30);
}
