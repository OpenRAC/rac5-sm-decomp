/* USA boot 0x01E7C988. Cache and load GIM images and prepare their GIF chains.
 * gnu-ee-trial with pinned. 1196/1332 linked bytes.
 * First differing word at +0x4. Confirm wrapper bool and return declarations, then recover independent GIF tag field updates.
 */
typedef struct {
    char unknown_00[4];
    unsigned short format;
    unsigned short swizzled;
    unsigned short width;
    unsigned short height;
    unsigned short bits_per_pixel;
    char unknown_0e[6];
    unsigned short conversion_flags;
} GimImage;

typedef struct {
    unsigned int vif[4];
    unsigned long gif_tag;
    unsigned long registers;
} TextureUploadHeader;

typedef struct {
    char unknown_00[0x10];
    GimImage *palette;
    char unknown_14[0x18];
    unsigned int size;
    const unsigned char *data;
    TextureUploadHeader *image_upload;
    TextureUploadHeader *palette_upload;
    char unknown_3c[0x28];
} SceGimPicture;

typedef struct tTEXMGR_ALPHA_COLOR_TOLERANCE AlphaTolerance;

extern int g_TEXMGR_NextTexture;
extern unsigned int g_TEXMGR_DefaultTexture;
extern SceGimPicture g_Textures[];
extern const unsigned char *D_01F706B8[];
extern char D_01F1EDB8[];

extern void MEM_AddAssetUsage__F12MEMAssetTypeUi(int, unsigned int);
extern void *MEM_memalign__FUiUi12MEMAssetTypePcUi(unsigned int, unsigned int, int, char *, unsigned int);
extern int sceGimPictureLoadFile__FP13SceGimPicturePCvii(void *, const void *, int, int);
extern GimImage *sceGimPictureGetImage__FP13SceGimPicture(SceGimPicture *);
extern void *sceGimPictureGetImagePixels__FP13SceGimPictureii(SceGimPicture *, int, int);
extern unsigned int *sceGimPictureGetPalettePixels__FP13SceGimPictureii(void *, int, int);
extern int TEXMGR_SetColorIndexWithColorTo__FP13SceGimPictureUiUiP29tTEXMGR_ALPHA_COLOR_TOLERANCE(
    SceGimPicture *, unsigned int, unsigned int, const AlphaTolerance *);
extern void TEXMGR_SwizzleTexture__FP13SceGimPicture(SceGimPicture *);

static inline void convert_alpha(unsigned char *rgba, unsigned int count)
{
    unsigned int i;
    for (i = 0; i < count; ++i, rgba += 4) {
        rgba[3] >>= 1;
        if (rgba[3] == 127)
            rgba[3] = 128;
    }
}

static inline void make_upload_header(TextureUploadHeader *upload, int quadwords)
{
    unsigned long tag;

    upload->vif[0] = 0;
    upload->vif[1] = 0;
    upload->vif[2] = 0;
    upload->vif[3] = 0x50000000 | (quadwords + 1);
    tag = upload->gif_tag;
    upload->registers = 0;
    tag = (tag & ~0x7FFFUL) | (quadwords & 0x7FFF) | 0x8000UL;
    tag &= 0x00007FFFBFFFFFFFUL;
    upload->gif_tag = tag | 0x0800000000000000UL;
}

unsigned int TEXMGR_LoadTextureFromMemory__FPCUcUibPbT2N22P29tTEXMGR_ALPHA_COLOR_TOLERANCE(
    const unsigned char *data, unsigned int size, unsigned char unused,
    unsigned char *loaded, unsigned char swizzle, unsigned char color_key,
    unsigned char reload, AlphaTolerance *tolerance)
{
    int existing = -1;
    int index;
    int i;
    SceGimPicture *picture;

    *loaded = 0;
    if (!data)
        return g_TEXMGR_DefaultTexture;

    index = g_TEXMGR_NextTexture;
    if (index >= 256)
        return 0xFFFFFFFFU;

    for (i = 0; i < index; ++i) {
        if (D_01F706B8[i] == data)
            existing = i;
    }
    if (existing != -1) {
        if (!reload)
            return existing;
        index = existing;
    } else {
        D_01F706B8[index] = data;
        MEM_AddAssetUsage__F12MEMAssetTypeUi(1, size);
    }

    picture = &g_Textures[index];
    picture->data = data;
    picture->size = size;
    picture->image_upload = MEM_memalign__FUiUi12MEMAssetTypePcUi(64, 64, 0, D_01F1EDB8, 0x421);
    picture->palette_upload = MEM_memalign__FUiUi12MEMAssetTypePcUi(64, 64, 0, D_01F1EDB8, 0x422);
    if (sceGimPictureLoadFile__FP13SceGimPicturePCvii(picture, picture->data, picture->size, 0)) {
        GimImage *image = sceGimPictureGetImage__FP13SceGimPicture(picture);
        unsigned char *pixels = sceGimPictureGetImagePixels__FP13SceGimPictureii(picture, 0, 0);
        int bits;

        if (color_key)
            TEXMGR_SetColorIndexWithColorTo__FP13SceGimPictureUiUiP29tTEXMGR_ALPHA_COLOR_TOLERANCE(
                picture, 0xFF00FF, 0, tolerance);

        if (image->format == 5 && (image->conversion_flags & 0xFF) != 0xCB) {
            unsigned int count = (unsigned int)image->width * image->height;
            unsigned int p;
            image->conversion_flags = (image->conversion_flags & 0xFF00) | 0xCB;
            for (p = 0; p < count; ++p) {
                unsigned char index = pixels[p];
                pixels[p] = (index & 0xE7) | ((index & 8) << 1) | ((index & 0x10) >> 1);
            }
        }

        if (swizzle && !image->swizzled && image->width >= 16 && !(image->width & 0x3F))
            TEXMGR_SwizzleTexture__FP13SceGimPicture(picture);

        if (image->format == 4 || image->format == 5) {
            unsigned char *colors = (unsigned char *)
                sceGimPictureGetPalettePixels__FP13SceGimPictureii(picture, 0, 0);
            GimImage *palette = picture->palette;
            unsigned int count = (unsigned int)palette->width * palette->height;
            unsigned int max_colors = image->format == 4 ? 16 : 256;
            if (count > max_colors)
                count = max_colors;
            if ((palette->conversion_flags & 0xFF00) != 0xAB00) {
                palette->conversion_flags = (palette->conversion_flags & 0xFF) | 0xAB00;
                if (picture->palette->format == 3 && image->height == 3)
                    convert_alpha(colors, count);
            }
        } else if (image->format == 3 && (image->conversion_flags & 0xFF00) != 0xAB00) {
            image->conversion_flags = (image->conversion_flags & 0xFF) | 0xAB00;
            convert_alpha(pixels, (unsigned int)image->width * image->height);
        }

        bits = (int)((unsigned int)image->width * image->height * image->bits_per_pixel);
        make_upload_header(picture->image_upload, bits / 128);
        make_upload_header(picture->palette_upload, image->format == 4 ? 4 : 64);
    }

    if (existing == -1)
        ++g_TEXMGR_NextTexture;
    return index;
}
