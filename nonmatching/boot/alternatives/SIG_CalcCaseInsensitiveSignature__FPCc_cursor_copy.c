/* USA SCUS_976.15 boot: SIG_CalcCaseInsensitiveSignature__FPCc,
 * 0x01E8D2E8..0x01E8D3C0, observed 216-byte body.
 * Null and empty strings return zero. ASCII lowercase is converted to uppercase
 * and slash to backslash; other byte values are preserved for the CRC32 table
 * update (same table as the accepted sibling SIG_CalcSignature__FPCci). When
 * the current byte is a separator, a lookahead cursor copied from the text
 * pointer at the top of the iteration skips the following separators with a
 * pre-increment; its result is not used, and the main cursor still advances
 * by one byte.
 * 9 December 2026 (pinned, -O2 -G0): the compiled instruction stream matches
 * retail in every scheduled instruction, register and branch; the only
 * difference is two short-loop padding nops the compiler's
 * mips_r5900_pad_loops pass inserts before the outer branch-likely of the
 * separator scan (compiled 224 bytes against 216). That pass counts the loop
 * from the label the delay-slot filler created after the scan load, and does
 * not count the three nops it has just inserted for the inner loop, so it
 * finds a four-word loop; retail (assembler-counted) sees seven words and adds
 * none. Deleting those two nops from the generated assembly gives 216 bytes and
 * 54 of 54 equal words. Source shape that mattered: the cursor copy before the
 * separator test (keeps the text pointer live past the copy, so the cursor
 * gets its own register), the pre-increment scan, and the main pointer stepped
 * at the end of the iteration. Not exact under any available profile.
 */
extern unsigned int g_signatureTable[];

unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const unsigned char *text) {
    unsigned int crc;
    if (text == 0)
        return 0;
    crc = 0xFFFFFFFFU;
    while (*text) {
        unsigned char character;
        const unsigned char *p;
        unsigned char c;
        p = text;
        if (*text == '/' || *text == 0x5C) {
            while ((c = *++p) == '/' || c == 0x5C)
                ;
        }
        character = *text;
        if (character >= 'a' && character <= 'z')
            character -= 'a' - 'A';
        if (character == '/')
            character = 0x5C;
        crc = (crc >> 8) ^ g_signatureTable[character ^ (crc & 0xFF)];
        text++;
    }
    return ~crc;
}
