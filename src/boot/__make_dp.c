/* RAC5 role
 * Symbol: __make_dp
 * Name: __make_dp
 * Kind: recovered
 * Subsystem: Runtime library / Software floating point
 * Confidence: high
 * Behavior: Builds a double from its class, sign, exponent and fraction.
 *   Fills the unpacked record on the stack and returns what __pack_d packs
 *   from it.
 * Evidence: The boot symbol table names this address. GCC's fp-bit.c has the
 *   routine under this name, with a double as result. __pack_d returns the
 *   packed double.
 * Scope: SCUS_976.15, BOOT 0x01E96C28, one placement
 */
struct dp_decl {
    int sign;
    int class;
    int exp;
    long long frac;
};

extern double __pack_d(struct dp_decl *x);

double __make_dp(int sign, int class, int exp, long long frac) {
    struct dp_decl x;
    x.sign = sign;
    x.class = class;
    x.exp = exp;
    x.frac = frac;
    return __pack_d(&x);
}
