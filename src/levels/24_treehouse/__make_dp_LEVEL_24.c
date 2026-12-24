/* RAC5 role
 * Symbol: __make_dp
 * Name: __make_dp
 * Kind: recovered
 * Subsystem: Runtime library / Software floating point
 * Confidence: high
 * Behavior: Builds a double from its class, sign, exponent and fraction.
 *   Fills the unpacked record on the stack and returns what func_1BB150 packs
 *   from it.
 * Evidence: The boot program contains the same routine under the symbol
 *   __make_dp: every word is equal but the target of the call. GCC's fp-bit.c
 *   has it under this name, with a double as result. func_1BB150 returns the
 *   packed double.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1BBCF8, one placement
 */
struct FourValues
{
    int first;
    int second;
    int third;
    long long fourth;
};
extern double func_1BB150(struct FourValues *);

double __make_dp(int first, int second, int third, long long fourth)
{
    struct FourValues values;
    values.first = first;
    values.second = second;
    values.third = third;
    values.fourth = fourth;
    return func_1BB150(&values);
}
