/* RAC5 role
 * Symbol: func_00AF50
 * Name: DecomposeHangulSyllable
 * Kind: descriptive
 * Subsystem: Text / Hangul
 * Confidence: high
 * Behavior: Splits a 16-bit Hangul syllable code into lead consonant, vowel
 *   and tail consonant, looks up a glyph code for each and appends the ones
 *   that exist to the output buffer. Returns 1 for a single glyph, one of two
 *   layout numbers chosen by the vowel for two or three glyphs, and 0 for a
 *   character outside the range; a code from 0x3131 to 0x3163 is stored alone
 *   as its low byte and returns 1.
 * Evidence: The offset 0x5400, the range 0x2BA4 and the divisors 28 and 21
 *   are those of the Hangul syllable block at 0xAC00. The tables D_0002FE58,
 *   D_0002FE28 and D_0002FE40 use 0xFF for a missing glyph and D_0002FE78
 *   holds two values per vowel; how the caller uses the returned number is not
 *   established here.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x00AF50; 21 complete USA placements
 *   share this behavior
 */

/* FRONTEND.REL:0x00AF50 */
struct Pair {
    int a;
    int b;
};

extern unsigned char D_0002FE28[];
extern unsigned char D_0002FE40[];
extern unsigned char D_0002FE58[];
extern struct Pair D_0002FE78[];

int func_00AF50(unsigned short code, unsigned char *out)
{
    unsigned int idx;
    unsigned short lead;
    unsigned char mid;
    unsigned char tail;
    unsigned char c;
    unsigned char v;
    unsigned char t;
    unsigned char *p;
    int n;

    if ((unsigned short)(code + 0x2854) < 0x2C) {
        code = (code & 0xFF) << 8;
    }
    if ((unsigned int)(code - 0x3131) < 0x33) {
        out[0] = code;
        return 1;
    }
    idx = (unsigned short)(code + 0x5400);
    if (idx < 0x2BA4) {
        tail = idx % 28;
        lead = idx / 28;
        mid = lead % 21;
        lead = lead / 21;
        t = D_0002FE58[tail];
        c = D_0002FE28[lead];
        v = D_0002FE40[mid];
        p = out;
        if (c != 0xFF) {
            *p++ = c;
        }
        if (v != 0xFF) {
            *p++ = v;
        }
        if (t != 0xFF) {
            *p++ = t;
        }
        n = p - out;
        switch (n) {
        case 1:
            return 1;
        case 2:
            return D_0002FE78[mid].a;
        case 3:
            return D_0002FE78[mid].b;
        }
    }
    return 0;
}
