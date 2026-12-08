/* USA path signature, 200 bytes. Pinned GNU EE with -fno-schedule-insns
 * links 200 bytes with 45 differing words from +0x00 at twenty placements.
 * The reference and linked C agree on 132 distinct test inputs per placement.
 * Reopen with the register lifetimes and branches of the independent separator
 * lookahead. No matching credit.
 */
typedef unsigned int u32;

extern u32 D_00230040[];

u32 func_10D048(const unsigned char *path)
{
    u32 crc = 0xFFFFFFFFu;
    unsigned int value, low, high, index;
    const unsigned char *next, *scan;

    if (path == 0)
        return 0;

    value = *path;
    while (value != 0) {
        low = crc & 0xFFu;
        high = crc >> 8;
        next = path + 1;
        if (value == '/' || value == '\\') {
            /* The lookahead uses its own cursor. Each separator is still hashed. */
            scan = path + 1;
            while (*scan == '/' || *scan == '\\')
                ++scan;
        }
        if (*path == '/')
            index = low ^ '\\';
        else
            index = low ^ *path;
        crc = high ^ D_00230040[index];
        path = next;
        value = *path;
    }
    return ~crc;
}
