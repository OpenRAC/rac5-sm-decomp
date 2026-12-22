/* RAC5 role
 * Symbol: func_0A7D70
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
 *   are those of the Hangul syllable block at 0xAC00. The tables D_002144C8,
 *   D_00214498 and D_002144B0 use 0xFF for a missing glyph and D_002144E8
 *   holds two values per vowel; how the caller uses the returned number is not
 *   established here.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0A7D70; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0A7D70 */
struct Pair {
    int a;
    int b;
};

extern unsigned char D_00214498[];
extern unsigned char D_002144B0[];
extern unsigned char D_002144C8[];
extern struct Pair D_002144E8[];

int func_0A7D70(unsigned short code, unsigned char *out)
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
        t = D_002144C8[tail];
        c = D_00214498[lead];
        v = D_002144B0[mid];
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
            return D_002144E8[mid].a;
        case 3:
            return D_002144E8[mid].b;
        }
    }
    return 0;
}
