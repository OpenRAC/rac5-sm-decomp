/* RAC5 role
 * Symbol: TEXMGR_SetColorIndexWithColorTo__FP13SceGimPictureUiUiP29tTEXMGR_ALPHA_COLOR_TOLERANCE
 * Name: TEXMGR_SetColorIndexWithColorTo
 * Kind: recovered
 * Subsystem: Graphics / Textures
 * Confidence: high
 * Behavior: Replaces palette entries of a picture that match a key color. With
 *   a tolerance record, tests each channel against a range; without one,
 *   compares the 24 color bits exactly. Returns 1 when an entry was replaced
 *   and 0 otherwise, also for a palette that is not 32-bit.
 * Evidence: The boot symbol table names this address.
 *   sceGimPictureGetPalettePixels__FP13SceGimPictureii and
 *   sceGimPictureGetPalette__FP13SceGimPicture supply the entries and the
 *   header, whose kind must be 3.
 * Scope: SCUS_976.15, BOOT 0x01E7C6D0, one placement
 */

/* USA boot 0x01E7C6D0, 336 bytes. Same body as the accepted level copies of
 * this function.
 */
typedef struct {
    char pad_00[4];
    unsigned short kind_04;
    char pad_06[2];
    unsigned short n_08;
} Hdr;

extern unsigned int *sceGimPictureGetPalettePixels__FP13SceGimPictureii(void *o, int a, int b);
extern int sceGimPictureGetPalette__FP13SceGimPicture(void *o);

int TEXMGR_SetColorIndexWithColorTo__FP13SceGimPictureUiUiP29tTEXMGR_ALPHA_COLOR_TOLERANCE(void *o, unsigned int key, unsigned int val, unsigned char *col)
{
    unsigned int *ents;
    int hv;
    Hdr *h;
    unsigned int n;
    unsigned int i;
    unsigned int j;
    int found;
    unsigned char lo0;
    unsigned char lo1;
    unsigned int *p;
    unsigned char c0;
    unsigned char c1;
    unsigned int c2;

    ents = sceGimPictureGetPalettePixels__FP13SceGimPictureii(o, 0, 0);
    hv = sceGimPictureGetPalette__FP13SceGimPicture(o);
    h = (Hdr *)hv;
    if (h == 0 || h->kind_04 != 3) {
        return 0;
    }
    n = h->n_08;
    found = 0;
    if (col != 0) {
        lo0 = 255 - col[0];
        lo1 = 255 - col[1];
        for (i = 0; i < n; i++) {
            p = &ents[i];
            c0 = ((unsigned char *)p)[0];
            c1 = ((unsigned char *)p)[1];
            c2 = (*p & 0xFF0000) >> 16;
            if (c0 >= lo0 && col[2] >= c1 && c2 >= lo1) {
                *p = val;
                found = 1;
            }
        }
    } else {
        for (j = 0; j < n; j++) {
            if ((ents[j] & 0xFFFFFF) == key) {
                ents[j] = val;
                found = 1;
            }
        }
    }
    return found;
}
