/* USA FRONTEND.REL:0x008588. pinned links 1148 of 1332 bytes.
 * 320 differing words, first at +0x10. No matching credit.
 * Compare DMA tag field updates and the recorded texture-slot lifetime before retrying.
 */

typedef struct {
    char reserved[4];
    unsigned short format;
    unsigned short mode;
    unsigned short width;
    unsigned short height;
    unsigned short depth;
    char reserved_0e[6];
    unsigned short conversion;
} ImageInfo;

typedef struct {
    unsigned int dma[4];
    unsigned long transfer;
    unsigned long registers;
} Transfer;

typedef struct {
    char reserved[0x10];
    ImageInfo *palette;
    char reserved_14[0x18];
    int source_size;
    const unsigned char *source;
    Transfer *image_transfer;
    Transfer *palette_transfer;
    char reserved_3c[0x28];
} Image;

extern int D_0002B154[];
extern int D_0002B160;
extern char D_001075A0[];
extern Image D_0010EC88[];
extern const unsigned char *D_00122488[];

extern void func_01C780(int, int);
extern void *func_01C7C0(int, int, int, char *, int);
extern int func_005BC0(Image *, const unsigned char *, int, int);
extern ImageInfo *func_005C68(Image *);
extern unsigned char *func_005C98(Image *, int, int);
extern unsigned char *func_005D08(Image *, int, int);
extern int func_008260(Image *, unsigned int, unsigned int, unsigned char *);
extern void func_008430(Image *);

static __inline__ void reduce_alpha(unsigned char *pixels, unsigned int count)
{
    unsigned int i;
    for (i = 0; i < count; ++i, pixels += 4) {
        unsigned char alpha = pixels[3] >> 1;
        pixels[3] = alpha == 0x7f ? 0x80 : alpha;
    }
}

static __inline__ void build_transfer(Transfer *transfer, int count)
{
    transfer->dma[0] = 0;
    transfer->dma[1] = 0;
    transfer->dma[2] = 0;
    transfer->dma[3] = (unsigned int)(count + 1) | 0x50000000u;
    transfer->registers = 0;
    transfer->transfer = (transfer->transfer & 0x3fffffff8000ul)
                       | ((unsigned int)count & 0x7fffu)
                       | 0x800000000008000ul;
}

int func_008588(const unsigned char *source, int size, int reserved, unsigned char *flag,
                int swizzle, int replace_alpha_color, int reload, unsigned char *tolerance)
{
    int slot;
    int found = -1;
    int i;
    Image *image;

    *flag = 0;
    if (source == 0) {
        return D_0002B154[0];
    }
    slot = D_0002B160;
    if (slot >= 0x300) {
        return -1;
    }
    for (i = 0; i < slot; ++i) {
        if (D_00122488[i] == source) {
            found = i;
        }
    }
    if (found == -1) {
        D_00122488[slot] = source;
        func_01C780(1, size);
    } else {
        slot = found;
        if (!reload) {
            return found;
        }
    }

    image = &D_0010EC88[slot];
    image->source = source;
    image->source_size = size;
    image->image_transfer = func_01C7C0(0x40, 0x40, 0, D_001075A0, 0x421);
    image->palette_transfer = func_01C7C0(0x40, 0x40, 0, D_001075A0, 0x422);
    if (func_005BC0(image, image->source, image->source_size, 0)) {
        ImageInfo *info = func_005C68(image);
        unsigned char *pixels = func_005C98(image, 0, 0);
        int bits;

        if (replace_alpha_color) {
            func_008260(image, 0xff00ffu, 0, tolerance);
        }
        if (info->format == 5 && (info->conversion & 0xff) != 0xcb) {
            unsigned int count = (unsigned int)info->width * info->height;
            unsigned int p;

            info->conversion = (info->conversion & 0xff00) | 0xcb;
            for (p = 0; p < count; ++p) {
                unsigned char value = pixels[p];
                pixels[p] = (value & 0xe7) | ((value & 8) << 1) | ((value & 0x10) >> 1);
            }
        }
        if (swizzle && info->mode == 0 && info->width >= 16 && (info->width & 0x3f) == 0) {
            func_008430(image);
        }
        if ((unsigned int)(info->format - 4) < 2) {
            unsigned char *entries = func_005D08(image, 0, 0);
            ImageInfo *palette = image->palette;
            unsigned int count = (unsigned int)palette->width * palette->height;
            unsigned int limit = info->format == 4 ? 16 : 256;

            if (count > limit) {
                count = limit;
            }
            if ((palette->conversion & 0xff00) != 0xab00) {
                palette->conversion = (palette->conversion & 0xff) | 0xab00;
                if (image->palette->format == 3) {
                    reduce_alpha(entries, count);
                }
            }
        } else if (info->format == 3 && (info->conversion & 0xff00) != 0xab00) {
            unsigned int count = (unsigned int)info->width * info->height;
            info->conversion = (info->conversion & 0xff) | 0xab00;
            reduce_alpha(pixels, count);
        }
        bits = (int)((unsigned int)info->width * info->height * info->depth);
        build_transfer(image->image_transfer, bits / 128);
        build_transfer(image->palette_transfer, info->format == 4 ? 4 : 64);
    }
    if (found == -1) {
        ++D_0002B160;
    }
    return slot;
}
