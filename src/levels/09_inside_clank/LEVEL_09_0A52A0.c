/* RAC5 role
 * Symbol: func_0A52A0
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
 *   are those of the Hangul syllable block at 0xAC00. The tables D_001E5C48,
 *   D_001E5C18 and D_001E5C30 use 0xFF for a missing glyph and D_001E5C68
 *   holds two values per vowel; how the caller uses the returned number is not
 *   established here.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0A52A0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0A52A0 */
struct Pair {
    int a;
    int b;
};

extern unsigned char D_001E5C18[];
extern unsigned char D_001E5C30[];
extern unsigned char D_001E5C48[];
extern struct Pair D_001E5C68[];

int func_0A52A0(unsigned short code, unsigned char *out)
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
        t = D_001E5C48[tail];
        c = D_001E5C18[lead];
        v = D_001E5C30[mid];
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
            return D_001E5C68[mid].a;
        case 3:
            return D_001E5C68[mid].b;
        }
    }
    return 0;
}
