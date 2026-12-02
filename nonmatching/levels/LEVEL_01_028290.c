/* USA LEVEL_01.REL:0x028290, 68-byte body.
 * Pinned C reproduces the representative. Diagnostic links reproduce
 * all 20 compared placements with their independently identified local
 * callee and data slot. Reopen when the strict resolver can represent
 * those bindings and the callers' return declarations are reconciled.
 */
extern int func_0282D8(void);
extern unsigned char *D_001F3FAC;

long long func_028290(void)
{
    long long result = 0;

    if (func_0282D8() == 0) {
        int active = *(unsigned int *)(D_001F3FAC + 0x1c78) != 0;
        result = active;
    }
    return result;
}
