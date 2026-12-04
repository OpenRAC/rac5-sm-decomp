/*
 * USA boot 0x01EC5D28. The pinned compiler and assembler at -O2 -G0
 * link a 28-byte function against the 32-byte retail body. The first of
 * five differing words is at +0x0C. The compiler writes the product directly into a
 * general register. Reopen when a qualified route emits the separate low
 * product transfer used by this build.
 */
unsigned char func_01EC5D28(unsigned char packed)
{
    int high = packed >> 4;
    return packed - 6 * high;
}
