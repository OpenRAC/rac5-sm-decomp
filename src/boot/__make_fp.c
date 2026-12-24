/* RAC5 role
 * Symbol: __make_fp
 * Name: __make_fp
 * Kind: recovered
 * Subsystem: Runtime library / Software floating point
 * Confidence: high
 * Behavior: Builds a float from its class, sign, exponent and fraction. Fills
 *   the unpacked record on the stack and returns what __pack_f packs from it.
 * Evidence: The boot symbol table names this address. GCC's fp-bit.c has the
 *   routine under this name, with a float as result. __pack_f returns the
 *   packed float.
 * Scope: SCUS_976.15, BOOT 0x01E96F18, one placement
 */
struct sp_decl {
    int sign;
    int class;
    int exp;
    int frac;
};

extern float __pack_f(struct sp_decl *x);

float __make_fp(int sign, int class, int exp, int frac) {
    struct sp_decl x;
    x.sign = sign;
    x.class = class;
    x.exp = exp;
    x.frac = frac;
    return __pack_f(&x);
}
