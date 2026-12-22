/* RAC5 role
 * Symbol: func_0A5780
 * Name: RegisterTexture
 * Kind: descriptive
 * Subsystem: Texture manager
 * Confidence: high
 * Behavior: Registers a picture file in the texture table and returns its
 *   index. A file that is already in the table returns its old index unless a
 *   reload is asked for. The picture is loaded, an optional key color is made
 *   transparent, 8-bit pixel indices are reordered once, suitable pictures are
 *   swizzled, and the alpha values of the palette or of the pixels are halved
 *   once, with 127 raised to 128. Two upload tags are then built, one for the
 *   image and one for the 16 or 256 palette colors. A null file returns the
 *   default texture, and a full table returns 0xFFFFFFFF.
 * Evidence: The accepted wrapper TEXMGR_LoadTextureFromMemory calls this
 *   function, and func_0A2710, func_0A27E8, func_0A53A8 and func_0A5628 are
 *   the picture loader, the pixel lookup, the key color helper and the swizzle
 *   routine of the same source file. The table size is 0x300 and the counter
 *   is D_0020ABA0.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0A5780; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0A5780 */
typedef struct GimImage {
    char pad_00[4];
    unsigned short format;
    unsigned short order;
    unsigned short width;
    unsigned short height;
    unsigned short bpp;
    char pad_0E[6];
    unsigned short marks;
} GimImage;

typedef struct Picture {
    char pad_00[0x10];
    GimImage *palette;
    char pad_14[0x18];
} Picture;

typedef struct Texture {
    Picture picture;
    int size;
    char *data;
    unsigned int *imageTag;
    unsigned int *paletteTag;
    char pad_3C[0x28];
} Texture;

typedef struct Color {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} Color;

typedef struct GifTag {
    unsigned long loops : 15;
    unsigned long last : 1;
    unsigned long pad_16 : 30;
    unsigned long hasPrimitive : 1;
    unsigned long primitive : 11;
    unsigned long mode : 2;
    unsigned long registerCount : 4;
    unsigned long registers;
} GifTag;

extern int D_0020AB94;
extern int D_0020ABA0;
extern char *D_002C8108[];
extern Texture D_002B4908[];
extern char D_00225C98[];

extern void func_112680(int type, int size);
extern unsigned int *func_112740(unsigned int align, unsigned int size, int type, char *name, unsigned int line);
extern int func_0A2710(Picture *picture, char *data, int size, void *buffer);
extern GimImage *func_0A27B8(Picture *picture);
extern void *func_0A27E8(Picture *picture, int column, int frame);
extern Color *func_0A2858(Picture *picture, int column, int frame);
extern int func_0A53A8(Picture *picture, unsigned int key, unsigned int color, void *tolerance);
extern void func_0A5628(Picture *picture);

static __inline__ void HalveAlpha(Color *colors, unsigned int count)
{
    unsigned int i;

    for (i = 0; i < count; i++) {
        colors[i].a >>= 1;
        if (colors[i].a == 0x7F)
            colors[i].a = 0x80;
    }
}

static __inline__ void SetImageTag(GifTag *tag, unsigned int size)
{
    tag->registers = 0;
    tag->loops = size;
    tag->last = 1;
    tag->hasPrimitive = 0;
    tag->primitive = 0;
    tag->mode = 2;
    tag->registerCount = 0;
}

unsigned int func_0A5780(char *data, int size, int unused, unsigned char *created, int swizzle, int keyed, int reload,
                void *tolerance)
{
    int index;
    int found;
    int i;
    unsigned int j;
    unsigned int count;
    Texture *texture;
    GimImage *image;
    unsigned char *pixels;
    Color *colors;
    unsigned int colorCount;
    unsigned int *packet;
    int size128;
    int entries;

    *created = 0;
    if (data == 0)
        return D_0020AB94;
    if (D_0020ABA0 < 0x300) {
        index = D_0020ABA0;
        found = -1;
        for (i = 0; i < D_0020ABA0; i++) {
            if (D_002C8108[i] == data)
                found = i;
        }
        if (found != -1) {
            if (!reload)
                return found;
            index = found;
        } else {
            D_002C8108[index] = data;
        }
        if (data == 0)
            return 0;
        if (found == -1)
            func_112680(1, size);
        texture = &D_002B4908[index];
        texture->data = data;
        texture->size = size;
        texture->imageTag = func_112740(0x40, 0x40, 0, D_00225C98, 0x421);
        texture->paletteTag = func_112740(0x40, 0x40, 0, D_00225C98, 0x422);
        if (func_0A2710(&texture->picture, texture->data, texture->size, 0)) {
            image = func_0A27B8(&texture->picture);
            pixels = func_0A27E8(&texture->picture, 0, 0);
            if (keyed)
                func_0A53A8(&texture->picture, 0xFF00FF, 0, tolerance);
            if (image->format == 5 && (image->marks & 0xFF) != 0xCB) {
                image->marks = (image->marks & 0xFF00) | 0xCB;
                count = image->width * image->height;
                for (j = 0; j < count; j++)
                    pixels[j] = (pixels[j] & 0xE7) | ((pixels[j] & 8) << 1) | ((pixels[j] & 0x10) >> 1);
            }
            if (swizzle && image->order == 0 && image->width >= 16 && (image->width & 0x3F) == 0)
                func_0A5628(&texture->picture);
            if (image->format == 4 || image->format == 5) {
                colors = func_0A2858(&texture->picture, 0, 0);
                colorCount = texture->picture.palette->width * texture->picture.palette->height;
                if (image->format == 4) {
                    if (colorCount > 16)
                        colorCount = 16;
                } else {
                    if (colorCount > 256)
                        colorCount = 256;
                }
                if ((texture->picture.palette->marks & 0xFF00) != 0xAB00) {
                    texture->picture.palette->marks = (texture->picture.palette->marks & 0xFF) | 0xAB00;
                    switch (texture->picture.palette->format) {
                    case 0:
                    case 1:
                    case 2:
                        break;
                    case 3:
                        HalveAlpha(colors, colorCount);
                        break;
                    }
                }
            } else if (image->format == 3) {
                if ((image->marks & 0xFF00) != 0xAB00) {
                    image->marks = (image->marks & 0xFF) | 0xAB00;
                    HalveAlpha((Color *)pixels, image->width * image->height);
                }
            }
            size128 = image->width * image->height * image->bpp / 128;
            packet = texture->imageTag;
            packet[0] = 0;
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = (size128 + 1) | 0x50000000;
            packet += 4;
            SetImageTag((GifTag *)packet, size128);
            entries = 64;
            if (image->format == 4)
                entries = 4;
            packet = texture->paletteTag;
            packet[0] = 0;
            packet[1] = 0;
            packet[2] = 0;
            packet[3] = (entries + 1) | 0x50000000;
            packet += 4;
            SetImageTag((GifTag *)packet, entries);
        }
        if (found == -1)
            D_0020ABA0++;
        return index;
    }
    return 0xFFFFFFFF;
}
