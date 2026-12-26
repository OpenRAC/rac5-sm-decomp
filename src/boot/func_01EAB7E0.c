/* RAC5 role
 * Symbol: func_01EAB7E0
 * Name: ConvertRectangle
 * Kind: descriptive
 * Subsystem: RAD video / Color conversion
 * Confidence: high
 * Behavior: Converts one rectangle of a video frame to a packed pixel
 *   format. It computes the start addresses in the destination and in the
 *   luma, chroma and alpha planes, handles an odd first row and an odd last
 *   row with the single row function, and converts all other rows in pairs:
 *   first the columns up to a group boundary, then groups of four columns,
 *   then the rest. Flag 0x10000 swaps the chroma planes and flag 0x800 swaps
 *   luma and alpha.
 * Evidence: The four YUV_blit functions without a mask pass their format
 *   record to it. func_01EAB610 stores the converter functions that it calls,
 *   and S is the state that these converters read. The exact meaning of the copy
 *   modes in flag bits 28 to 30 is taken from the pitch changes only. The
 *   factors that YUV_init gives to the tables, 2.018 and 0.391 for the byte at S
 *   + 0x10 and 1.596 and 0.814 for the one at S + 0x14, are those of Cb and Cr.
 *   Flag 0x10000 exchanges the planes together with the tables; BinkOpen sets it
 *   for the older formats BIKf and BIKg, and the films of the game are BIKi.
 * Scope: SCUS_976.15, BOOT 0x01EAB7E0, one placement
 */

/* USA boot 0x01EAB7E0, 1340 bytes. The names yuv_*_01FD3AD0 to
 * yuv_*_01FD3AEC are descriptive: the game has no symbols for these words.
 */
typedef struct {
    unsigned int pixel_bytes;
    unsigned int even_shift;
    void (*even_blocks)(unsigned int groups);
    unsigned int odd_shift;
    void (*odd_blocks)(unsigned int groups);
    void (*single_row)(unsigned int x, unsigned int width);
    unsigned int (*edge_columns)(unsigned int width, unsigned int x);
} YuvFormat;

typedef struct {
    int state;
    void *data;
    int pitch;
} YuvPlane;

typedef struct {
    unsigned char *dest;
    unsigned char *dest_next;
    unsigned char *luma;
    unsigned char *luma_next;
    unsigned char *cb;
    unsigned char *cr;
    unsigned char *alpha;
    unsigned char *alpha_next;
    int pitch;
    unsigned char *dest_start;
} YuvState;

extern YuvState S;
extern void (*yuv_one_row_01FD3AD0)(unsigned int x, unsigned int width);
extern unsigned int (*yuv_edge_columns_01FD3AD4)(unsigned int width, unsigned int x);
extern unsigned int yuv_column_mask_01FD3ADC;
extern void (*yuv_even_blocks_01FD3AE8)(unsigned int groups);
extern void (*yuv_odd_blocks_01FD3AEC)(unsigned int groups);

extern void func_01EAB610(unsigned int flags, const int *pitch, unsigned int width, unsigned int height,
                          const YuvFormat *format, int *row_advance);

void func_01EAB7E0(unsigned int dest, unsigned int dest_x, unsigned int dest_y, int pitch,
                   const YuvPlane *planes, unsigned int src_x, unsigned int src_y, unsigned int width,
                   unsigned int height, unsigned int flags, const YuvFormat *format)
{
    int dest_advance;
    int luma_advance, alpha_advance, cb_advance, cr_advance;
    int luma_pitch, alpha_pitch, cb_pitch, cr_pitch;
    int row, last;
    unsigned int first;
    int odd_x;
    int dest_pitch = pitch;

    luma_pitch = planes[0].pitch;
    alpha_pitch = planes[0].pitch;
    cb_pitch = planes[2].pitch;
    cr_pitch = planes[1].pitch;

    if ((flags & 0x70000000) == 0x60000000) {
        luma_pitch *= 2;
        alpha_pitch *= 2;
        src_y >>= 1;
        height >>= 1;
        cb_pitch *= 2;
        pitch = dest_pitch * 2;
        cr_pitch *= 2;
    }

    /* Move the start to a word boundary; the pixels skipped are added to the column. */
    S.dest_start = (unsigned char *)dest;
    if (format->pixel_bytes == 2) {
        if ((dest & 3) == 2) {
            dest &= 0xFFFFFFFC;
            dest_x += 1;
        }
    } else if (format->pixel_bytes == 3) {
        if (((dest - 3) & 3) == 0) {
            dest -= 3;
            dest_x += 1;
        } else if (((dest - 6) & 3) == 0) {
            dest -= 6;
            dest_x += 2;
        } else if (((dest - 9) & 3) == 0) {
            dest -= 9;
            dest_x += 3;
        }
    }

    S.dest = (unsigned char *)dest + (dest_y * dest_pitch + dest_x * format->pixel_bytes);
    if ((flags & 0x70000000) == 0x20000000 || (flags & 0x70000000) == 0x50000000)
        pitch *= 2;
    func_01EAB610(flags, &pitch, width, height, format, &dest_advance);
    S.dest_next = S.dest + pitch;

    /* The luma and alpha planes trade places when the caller asks for the alpha image. */
    if (flags & 0x800) {
        int t = luma_pitch;

        S.luma = planes[3].data;
        luma_pitch = alpha_pitch;
        S.alpha = planes[0].data;
        alpha_pitch = t;
    } else {
        S.luma = planes[0].data;
        S.alpha = planes[3].data;
    }
    S.luma = S.luma + src_x + src_y * luma_pitch;
    S.alpha = S.alpha + src_x + src_y * alpha_pitch;
    S.luma_next = S.luma + luma_pitch;
    S.alpha_next = S.alpha + alpha_pitch;

    if (flags & 0x10000) {
        int t = cb_pitch;

        cb_pitch = cr_pitch;
        cr_pitch = t;
        S.cb = planes[1].data;
        S.cr = planes[2].data;
    } else {
        S.cb = planes[2].data;
        S.cr = planes[1].data;
    }
    S.cb = S.cb + (src_x >> 1) + (src_y >> 1) * cb_pitch;
    S.cr = S.cr + (src_x >> 1) + (src_y >> 1) * cr_pitch;

    luma_advance = luma_pitch - width;
    alpha_advance = alpha_pitch - width;
    cb_advance = cb_pitch - (width >> 1);
    cr_advance = cr_pitch - (width >> 1);
    odd_x = src_x & 1;
    if ((width & 1) && odd_x) {
        --cb_advance;
        --cr_advance;
    }

    row = src_y;
    last = src_y + height - 1;
    if ((row & 1) && row <= last) {
        ++row;
        yuv_one_row_01FD3AD0(src_x, width);
        S.luma += luma_advance;
        S.alpha += alpha_advance;
        S.luma_next = S.luma + luma_pitch;
        S.alpha_next = S.alpha + alpha_pitch;
        S.cb += cb_advance;
        S.cr += cr_advance;
        S.dest += dest_advance;
        S.dest_next = S.dest + pitch;
    }

    /* Columns up to the next group of four destination pixels. */
    first = (4 - (dest_x & 3)) & 3;
    if (width < first)
        first = width;
    while (row < last) {
        unsigned int columns = width;
        unsigned int x = src_x;
        unsigned int groups;
        unsigned int rest;

        if (first) {
            columns -= first;
            x = yuv_edge_columns_01FD3AD4(first, src_x);
        }
        rest = columns;
        groups = (columns & ~yuv_column_mask_01FD3ADC) >> 2;
        rest -= groups * 4;
        if (groups) {
            if (x & 1)
                yuv_odd_blocks_01FD3AEC(groups);
            else
                yuv_even_blocks_01FD3AE8(groups);
        }
        x += groups * 4;
        if (rest)
            yuv_edge_columns_01FD3AD4(rest, x);
        row += 2;
        S.luma = S.luma_next + luma_advance;
        S.luma_next = S.luma + luma_pitch;
        S.alpha = S.alpha_next + alpha_advance;
        S.dest = S.dest_next + dest_advance;
        S.alpha_next = S.alpha + alpha_pitch;
        S.dest_next = S.dest + pitch;
        S.cb += cb_advance;
        S.cr += cr_advance;
    }
    if (row <= last)
        yuv_one_row_01FD3AD0(src_x, width);
}
