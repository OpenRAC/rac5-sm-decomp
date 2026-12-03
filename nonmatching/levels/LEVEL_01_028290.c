/* USA LEVEL_01.REL:0x028290, 68-byte body.
 * The pinned compiler and the strict resolver reproduce all 20 placements
 * with reviewed local call and data bindings. This source is retained.
 * The routine returns 0 or 1. A common long long declaration preserves
 * 47 of the 56 changed caller objects; nine Quodrona table-index users
 * acquire a narrowing sequence. Word-valued callee variants measured
 * 52 or 64 bytes. Reopen when the return ABI preserves those callers.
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
