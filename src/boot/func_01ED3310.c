/* USA SCUS_976.15, 0x01ED3310, 76-byte body.
 * Bounded variadic formatting wrapper. It forwards the remaining count to
 * the formatter and subtracts the observed return from the caller's count.
 */
typedef int (*FormatOutput)(void *context, unsigned int *remaining, int ch);

extern int func_01ED25A8(FormatOutput, void *, unsigned int, const char *, void *);

int func_01ED3310(FormatOutput output, void *context, unsigned int *remaining,
                  const char *format, ...)
{
    /* The measured EE variadic ABI puts the four unnamed GPR slots
       immediately below the address returned by __builtin_next_arg. */
    char *args = (char *)__builtin_next_arg(format) - 0x20;
    int count = func_01ED25A8(output, context, *remaining, format, args);

    *remaining -= count;
    return count;
}
