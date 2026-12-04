/* USA boot SCUS_976.15, func_01E9B0A8.
 * Applies a kind-specific fixup with a replacement value of zero.
 * ProDG 2.95.3 and Ps2EeAs reproduce the 28-byte body in an isolated link.
 */
extern int func_01E9AE08(void *site, unsigned int type, unsigned int value);

int func_01E9B0A8(void *site, unsigned int type)
{
    return func_01E9AE08(site, type, 0);
}
