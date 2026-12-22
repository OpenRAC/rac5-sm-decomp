/* RAC5 role
 * Symbol: func_08B768
 * Name: DrawTextEndingAt
 * Kind: descriptive
 * Subsystem: Text / Draw
 * Confidence: high
 * Behavior: Draws a string so that it ends at the given screen position,
 *   walking from the last character to the first. A character preceded by code
 *   0x90 selects a colour from a table when colour codes are enabled, code
 *   0x95 skips an embedded icon sequence without drawing it, and codes 0x92
 *   and 0x93 choose the font of the next character. Every other character
 *   moves the pen left by its width plus one and is drawn there. It stops when
 *   a glyph would lie completely left of the screen, and stores the current
 *   colour at the end.
 * Evidence: func_089E08 returns the texture cell, width and baseline drop of
 *   a character, func_08D7F0 draws a textured quad, and func_0F0F28 decodes
 *   the embedded icon number and its length. D_00150A74 keeps the previous
 *   colour across calls.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x08B768; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x08B768 */
struct Col {
    unsigned char a, b, c, d;
};

extern unsigned char D_00150A74;
extern unsigned int D_00150A70;
extern unsigned int *D_00150C4C;
extern unsigned char D_00150A90;
extern unsigned int D_00150C08[];
extern void *D_00150A50[];

extern int func_08A0C0(char *text);
extern int func_0F0F28(unsigned char *text, int *used);
extern struct Col func_089E08(unsigned char idx, unsigned char sel);
extern void func_08D7F0(void *tex, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

static __inline__ int FontOf(unsigned char c, unsigned char isFont)
{
    return isFont ? c - 0x92 : 0;
}

/* The codes 0x80 to 0x83 use cells one line taller. */
static __inline__ int ExtraLine(unsigned char c)
{
    int extra;

    if ((unsigned char)(c + 0x80) <= 3) {
        extra = 1;
    } else {
        extra = 0;
    }
    return extra;
}

void func_08B768(short x, short y, unsigned char *text)
{
    unsigned int color;
    int i;
    int used;
    unsigned char c;
    unsigned char prev;
    int sel;
    int code;
    int isFont;
    int font;
    int extra;
    struct Col g;

    if (text == 0) {
        return;
    }
    if (D_00150A74 != 0) {
        color = D_00150A70;
    } else {
        color = *D_00150C4C;
    }
    D_00150A70 = color;
    for (i = func_08A0C0((char *)text) - 1; i >= 0; i--) {
        c = text[i];
        sel = 0;
        if (i > 0) {
            prev = text[i - 1];
            if ((prev ^ 0x90) == 0) {
                if (D_00150A90 != 0) {
                    code = c - 1;
                    if ((unsigned char)code >= 0x10) {
                        color = D_00150C08[0];
                    } else {
                        color = D_00150C08[code];
                    }
                }
                i--;
                continue;
            }
            if ((prev ^ 0x95) == 0) {
                used = 0;
                func_0F0F28(text + (i + 1), &used);
                i--;
                i -= used;
                continue;
            }
            isFont = (unsigned char)(prev - 0x92) < 2;
            if (isFont) {
                sel = FontOf(prev, isFont);
                i--;
            }
        }
        g = (font = sel, func_089E08(c, font));
        extra = ExtraLine(text[i]);
        x -= g.c + 1;
        if (x < 0 && x + g.c < 0) {
            break;
        }
        func_08D7F0(D_00150A50[font], x, y + (signed char)g.d - 0xF, x + g.c, y + (signed char)g.d, g.a, g.b, g.a + g.c, g.b + 0xF + extra, color);
    }
    D_00150A70 = color;
}
