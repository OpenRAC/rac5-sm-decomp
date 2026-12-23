/* RAC5 role
 * Symbol: TEXMGR_LoadTextureFromMemory__FPCUcUibPbT2N22P29tTEXMGR_ALPHA_COLOR_TOLERANCE
 * Name: TEXMGR_LoadTextureFromMemory
 * Kind: recovered
 * Subsystem: Graphics / Textures
 * Confidence: high
 * Behavior: Registers a GIM image that is already in memory and returns its
 *   texture number. A pointer that was registered before returns its old
 *   number unless a reload is asked for; a null pointer returns the default
 *   texture and a full table returns all ones. For a new texture it allocates
 *   two upload packets, loads the picture, optionally applies the colour key
 *   and swizzling, rearranges the palette indices, halves the alpha values
 *   once, and writes the transfer tags of image and palette.
 * Evidence: The boot symbol table names this address and the allocation
 *   calls pass the file name 'ENGINE/UTIL/PS2TextureManager.cpp'. D_01F706B8
 *   holds the source pointer of each of the 256 textures. The markers 0xCB and
 *   0xAB00 in the image flags record the finished conversions; the third
 *   parameter is not read here.
 * Scope: SCUS_976.15, BOOT 0x01E7C988, one placement
 */

/* USA boot 0x01E7C988, 1332 bytes. */
typedef struct {
    int unknown_00;
    unsigned short format;
    unsigned short swizzled;
    unsigned short width;
    unsigned short height;
    unsigned short bits_per_pixel;
    unsigned char unknown_0e[6];
    unsigned short conversion_flags;
} GimImage;

typedef struct {
    unsigned long nloop : 15;
    unsigned long eop : 1;
    unsigned long pad10 : 30;
    unsigned long pre : 1;
    unsigned long prim : 11;
    unsigned long flg : 2;
    unsigned long nreg : 4;
    unsigned long regs;
} GifTag;

typedef struct {
    unsigned char unknown_00[0x10];
    GimImage *palette;
    unsigned char unknown_14[0x18];
    unsigned int size;
    const unsigned char *data;
    unsigned int *image_upload;
    unsigned int *palette_upload;
    unsigned char unknown_3c[0x28];
} SceGimPicture;

struct tTEXMGR_ALPHA_COLOR_TOLERANCE;

extern int g_TEXMGR_NextTexture;
extern unsigned int g_TEXMGR_DefaultTexture;
extern SceGimPicture g_Textures[];
extern const unsigned char *D_01F706B8[];
extern char D_01F1EDB8[];

extern void MEM_AddAssetUsage__F12MEMAssetTypeUi(int type, unsigned int size);
extern void *MEM_memalign__FUiUi12MEMAssetTypePcUi(unsigned int align, unsigned int size, int type, char *file, unsigned int line);
extern int sceGimPictureLoadFile__FP13SceGimPicturePCvii(SceGimPicture *, const void *, int, int);
extern GimImage *sceGimPictureGetImage__FP13SceGimPicture(SceGimPicture *);
extern int sceGimPictureGetImagePixels__FP13SceGimPictureii(SceGimPicture *, int, int);
extern unsigned int *sceGimPictureGetPalettePixels__FP13SceGimPictureii(SceGimPicture *, int, int);
extern int TEXMGR_SetColorIndexWithColorTo__FP13SceGimPictureUiUiP29tTEXMGR_ALPHA_COLOR_TOLERANCE(
    SceGimPicture *, unsigned int, unsigned int, const struct tTEXMGR_ALPHA_COLOR_TOLERANCE *);
extern void TEXMGR_SwizzleTexture__FP13SceGimPicture(SceGimPicture *);

static inline void HalveAlpha(unsigned char *rgba, unsigned int count)
{
    unsigned int i;

    for (i = 0; i < count; i++) {
        rgba[i * 4 + 3] >>= 1;
        if (rgba[i * 4 + 3] == 127)
            rgba[i * 4 + 3] = 128;
    }
}

/* Writes the VIF and GIF tags of an image transfer and leaves the pointer on the GIF tag. */
#define MAKE_UPLOAD_HEADER(packet, source, quadwords)   \
    {                                                   \
        int count = (quadwords);                        \
                                                        \
        packet = (source);                              \
        packet[0] = 0;                                  \
        packet[1] = 0;                                  \
        packet[2] = 0;                                  \
        packet[3] = 0x50000000 | (count + 1);           \
        packet += 4;                                    \
        ((GifTag *)packet)->nloop = count;              \
        ((GifTag *)packet)->eop = 1;                    \
        ((GifTag *)packet)->pre = 0;                    \
        ((GifTag *)packet)->prim = 0;                   \
        ((GifTag *)packet)->flg = 2;                    \
        ((GifTag *)packet)->nreg = 0;                   \
        ((GifTag *)packet)->regs = 0;                   \
    }

unsigned int TEXMGR_LoadTextureFromMemory__FPCUcUibPbT2N22P29tTEXMGR_ALPHA_COLOR_TOLERANCE(
    const unsigned char *data, unsigned int size, int unused, unsigned char *loaded, int swizzle,
    int color_key, int reload, struct tTEXMGR_ALPHA_COLOR_TOLERANCE *tolerance)
{
    SceGimPicture *picture;
    int existing;
    int index;
    int i;
    unsigned int *packet;

    *loaded = 0;
    if (data == 0)
        return g_TEXMGR_DefaultTexture;
    if (g_TEXMGR_NextTexture < 256) {
        index = g_TEXMGR_NextTexture;
        existing = -1;
        for (i = 0; i < g_TEXMGR_NextTexture; i++) {
            if (D_01F706B8[i] == data)
                existing = i;
        }
        if (existing != -1) {
            if (!reload)
                return existing;
            index = existing;
        } else {
            D_01F706B8[index] = data;
        }
        if (data == 0)
            return 0;
        if (existing == -1)
            MEM_AddAssetUsage__F12MEMAssetTypeUi(1, size);

        picture = &g_Textures[index];
        picture->data = data;
        picture->size = size;
        picture->image_upload = (unsigned int *)MEM_memalign__FUiUi12MEMAssetTypePcUi(64, 64, 0, D_01F1EDB8, 0x421);
        picture->palette_upload = (unsigned int *)MEM_memalign__FUiUi12MEMAssetTypePcUi(64, 64, 0, D_01F1EDB8, 0x422);
        if (sceGimPictureLoadFile__FP13SceGimPicturePCvii(picture, picture->data, picture->size, 0)) {
            int colors;
            GimImage *image = sceGimPictureGetImage__FP13SceGimPicture(picture);
            unsigned char *pixels = (unsigned char *)sceGimPictureGetImagePixels__FP13SceGimPictureii(picture, 0, 0);

            if (color_key)
                TEXMGR_SetColorIndexWithColorTo__FP13SceGimPictureUiUiP29tTEXMGR_ALPHA_COLOR_TOLERANCE(
                    picture, 0xFF00FF, 0, tolerance);

            if (image->format == 5 && (image->conversion_flags & 0xFF) != 0xCB) {
                unsigned int count;
                unsigned int p;

                image->conversion_flags = (image->conversion_flags & 0xFF00) | 0xCB;
                count = image->width * image->height;
                for (p = 0; p < count; p++)
                    pixels[p] = (pixels[p] & 0xE7) | ((pixels[p] & 8) << 1) | ((pixels[p] & 0x10) >> 1);
            }

            if (swizzle && !image->swizzled && image->width >= 16 && !(image->width & 0x3F))
                TEXMGR_SwizzleTexture__FP13SceGimPicture(picture);

            if (image->format == 4 || image->format == 5) {
                unsigned char *rgba = (unsigned char *)sceGimPictureGetPalettePixels__FP13SceGimPictureii(picture, 0, 0);
                unsigned int count = picture->palette->width * picture->palette->height;

                if (image->format == 4) {
                    if (count > 16)
                        count = 16;
                } else {
                    if (count > 256)
                        count = 256;
                }
                if ((picture->palette->conversion_flags & 0xFF00) != 0xAB00) {
                    picture->palette->conversion_flags = (picture->palette->conversion_flags & 0xFF) | 0xAB00;
                    switch (picture->palette->format) {
                    case 0:
                    case 1:
                    case 2:
                        break;
                    case 3:
                        HalveAlpha(rgba, count);
                        break;
                    }
                }
            } else if (image->format == 3) {
                if ((image->conversion_flags & 0xFF00) != 0xAB00) {
                    image->conversion_flags = (image->conversion_flags & 0xFF) | 0xAB00;
                    HalveAlpha(pixels, image->width * image->height);
                }
            }

            MAKE_UPLOAD_HEADER(packet, picture->image_upload, image->width * image->height * image->bits_per_pixel / 128);
            colors = 64;
            if (image->format == 4)
                colors = 4;
            MAKE_UPLOAD_HEADER(packet, picture->palette_upload, colors);
        }

        if (existing == -1)
            g_TEXMGR_NextTexture++;
        return index;
    }
    return 0xFFFFFFFF;
}
