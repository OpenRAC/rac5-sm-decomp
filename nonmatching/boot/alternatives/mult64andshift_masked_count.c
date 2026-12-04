/* USA SCUS_976.15 boot mult64andshift alternative at 0x01EB0C40.
 * Explicitly models the six-bit EE variable-shift count for callers beyond
 * the two verified Bink sites, which both pass 16. The pinned route links
 * 52/48 bytes, first difference at +0x04. Reopen with a route that absorbs
 * the mask into the shift while preserving multiply-low allocation.
 */
int mult64andshift(unsigned int left, unsigned int right, int shift)
{
    unsigned long long product = (unsigned long long)left * right;

    return (int)(product >> ((unsigned int)shift & 63));
}
