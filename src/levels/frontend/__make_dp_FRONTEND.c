/* FRONTEND:0x023FA0 -- creates a double from its unpacked fields. */
typedef enum {
    CLASS_SNAN,
    CLASS_QNAN,
    CLASS_ZERO,
    CLASS_NUMBER,
    CLASS_INFINITY
} fp_class_type;

typedef struct fp_number_type {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    union {
        unsigned long long ll;
        unsigned int l[2];
    } fraction;
} fp_number_type;

extern double func_0233F8(fp_number_type *);

double __make_dp(fp_class_type class, unsigned int sign, int exponent,
                 unsigned long long fraction)
{
    fp_number_type values;
    values.class = class;
    values.sign = sign;
    values.normal_exp = exponent;
    values.fraction.ll = fraction;
    return func_0233F8(&values);
}
