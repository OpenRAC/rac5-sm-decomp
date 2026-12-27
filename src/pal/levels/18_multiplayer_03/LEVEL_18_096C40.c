/* RAC5 role
 * Symbol: func_096C40
 * Name: ReadGlyphMetrics
 * Kind: descriptive
 * Subsystem: Frontend / Fonts
 * Confidence: medium
 * Behavior: Forms texture coordinates from an index and reads three bytes
 *   from the selected table.
 * Evidence: Both tables have a stride of five bytes. Selectors outside zero
 *   and one leave the final fields unspecified.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0972C8
 */

struct Col {
    unsigned char a, b, c;
    unsigned char d, e;
};
struct Pal {
    char pad[0x1AC];
    unsigned char (*t0)[5];
    unsigned char (*t1)[5];
};
extern struct Pal *D_001E0428;

struct Col func_096C40(unsigned char idx, unsigned char sel)
{
    struct Col r;
    struct Col o;

    r.a = idx << 4;
    r.b = idx & 0xF0;
    switch (sel) {
    case 0:
        r.c = D_001E0428->t0[idx][2];
        r.d = D_001E0428->t0[idx][3];
        r.e = D_001E0428->t0[idx][4];
        break;
    case 1:
        r.c = D_001E0428->t1[idx][2];
        r.d = D_001E0428->t1[idx][3];
        r.e = D_001E0428->t1[idx][4];
        break;
    }
    o = r;
    return o;
}
