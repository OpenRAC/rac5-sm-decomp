/* USA LEVEL_17.REL:0x14F0C0 (76 bytes).
 * Pinned compiler and GNU EE assembler, default options.
 * Linked 76/76 bytes with 5 differing words,
 * first at +0x1C. No matching credit.
 * Reopen with the predicate-result transfer and the shared return.
 */

extern int func_037A10(char *object);
extern int func_037C08(char *object);

int func_14F0C0(char *object)
{
    long long result = 0;

    if (func_037A10(object) == 0)
        result = func_037C08(object) == 0;
    return result;
}
