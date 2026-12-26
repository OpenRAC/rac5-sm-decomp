/* RAC5 role
 * Symbol: func_01EABD20
 * Name: ConvertMarkedBlocks
 * Kind: descriptive
 * Subsystem: RAD video / Color conversion
 * Confidence: high
 * Behavior: Converts the marked 16 by 16 blocks of a video frame to a packed
 *   pixel format and leaves the other blocks of the destination unchanged. It
 *   reads two mark bytes at a time, of two mark rows in the mode that converts
 *   every other row, converts one block or both together in row pairs with the
 *   group function of the format, and moves the shared state to the next
 *   blocks. Columns and rows that do not fill a block are handed to
 *   func_01EAB7E0.
 * Evidence: The four YUV_blit mask functions pass their format record, the
 *   mark bytes and the pitch of the marks to it. func_01EAB610 and func_01EAB7E0
 *   are the functions for the same conversion without marks. The code compares
 *   the copy mode with 0x30000000 twice; the reason is not known. The factors
 *   that YUV_init gives to the tables, 2.018 and 0.391 for the byte at S + 0x10
 *   and 1.596 and 0.814 for the one at S + 0x14, are those of Cb and Cr. Flag
 *   0x10000 exchanges the planes together with the tables; BinkOpen sets it for
 *   the older formats BIKf and BIKg, and the films of the game are BIKi.
 * Scope: SCUS_976.15, BOOT 0x01EABD20, one placement
 */

/* USA boot 0x01EABD20, 3564 bytes. The name yuv_even_blocks_01FD3AE8 is
 * descriptive: the game has no symbol for this word.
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
extern void (*yuv_even_blocks_01FD3AE8)(unsigned int groups);

extern void func_01EAB610(unsigned int flags, const int *pitch, unsigned int width, unsigned int height,
                          const YuvFormat *format, int *row_advance);
extern void func_01EAB7E0(unsigned int dest, unsigned int dest_x, unsigned int dest_y, int pitch,
                          const YuvPlane *planes, unsigned int src_x, unsigned int src_y, unsigned int width,
                          unsigned int height, unsigned int flags, const YuvFormat *format);
extern unsigned int mult64anddiv(unsigned int, unsigned int, unsigned int);

/* Steps the state to the next pair of rows. */
#define NEXT_ROWS(dest_step, luma_step, alpha_step, cb_step, cr_step) \
    S.luma = S.luma_next + (luma_step);                               \
    S.luma_next = S.luma + luma_pitch;                                \
    S.alpha = S.alpha_next + (alpha_step);                            \
    S.dest = S.dest_next + (dest_step);                               \
    S.alpha_next = S.alpha + alpha_pitch;                             \
    S.cb += (cb_step);                                                \
    S.cr += (cr_step);                                                \
    S.dest_next = S.dest + pitch;

/* Moves the state to the right by a number of luma columns. */
#define NEXT_COLUMNS(columns, bytes)                                  \
    S.luma += (columns);                                              \
    S.luma_next += (columns);                                         \
    S.alpha += (columns);                                             \
    S.alpha_next += (columns);                                        \
    S.cb += (columns) / 2;                                            \
    S.cr += (columns) / 2;                                            \
    S.dest += (bytes);                                                \
    S.dest_next += (bytes);

void func_01EABD20(unsigned int dest, unsigned int dest_x, unsigned int dest_y, int pitch,
                   const unsigned char *mask, int mask_pitch, const YuvPlane *planes, int src_x,
                   unsigned int src_y, unsigned int width, unsigned int height, unsigned int flags,
                   const YuvFormat *format)
{
    YuvState saved;
    int luma_advance;
    int dest_advance16, dest_advance32;
    int mask_advance;
    int luma_advance16, alpha_advance16, cb_advance16, cr_advance16;
    int luma_advance32, alpha_advance32, cb_advance32, cr_advance32;
    int luma_row, alpha_row, cb_row, cr_row, dest_row;
    int mask_field;
    int dest_pitch = pitch;
    int plane_pitch;
    unsigned int full_height = height;
    unsigned int scale;
    int luma_pitch, alpha_pitch, cb_pitch, cr_pitch;
    int last_y, last_x;
    unsigned int block_bytes;
    int x, y, i;
    const unsigned char *marks;

    luma_pitch = planes[0].pitch;
    alpha_pitch = planes[0].pitch;
    cb_pitch = planes[2].pitch;
    cr_pitch = planes[1].pitch;

    /* Every other row: the marks of both fields are then combined. */
    if ((flags & 0x70000000) == 0x60000000) {
        src_y >>= 1;
        height >>= 1;
        luma_pitch *= 2;
        alpha_pitch *= 2;
        cb_pitch *= 2;
        pitch = dest_pitch * 2;
        cr_pitch *= 2;
        mask_field = mask_pitch;
        mask_pitch *= 2;
    } else {
        mask_field = 0;
    }

    S.dest = (unsigned char *)dest + (dest_y * dest_pitch + dest_x * format->pixel_bytes);
    S.dest_start = (unsigned char *)dest;
    if ((flags & 0x70000000) == 0x20000000 || (flags & 0x70000000) == 0x50000000)
        pitch *= 2;
    mask_advance = mask_pitch - (width >> 4);
    luma_advance = pitch;
    func_01EAB610(flags, &luma_advance, 16, height, format, &dest_advance16);
    func_01EAB610(flags, &pitch, 32, height, format, &dest_advance32);

    /* The copy modes that double the width; the game program tests 0x30000000 twice. */
    if ((flags & 0x70000000) == 0x30000000 || (flags & 0x70000000) == 0x50000000
        || (flags & 0x70000000) == 0x30000000 || (flags & 0x70000000) == 0x40000000)
        scale = 2;
    else
        scale = 1;
    block_bytes = format->pixel_bytes * scale * 16;
    S.dest_next = S.dest + pitch;

    /* The luma and alpha planes trade places when the caller asks for the alpha image. */
    if (flags & 0x800) {
        int t = luma_pitch;

        S.luma = planes[3].data;
        luma_pitch = alpha_pitch;
        S.alpha = planes[0].data;
        alpha_pitch = t;
        plane_pitch = planes[3].pitch;
    } else {
        plane_pitch = planes[0].pitch;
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
    S.cb = S.cb + ((unsigned int)src_x >> 1) + (src_y >> 1) * cb_pitch;
    S.cr = S.cr + ((unsigned int)src_x >> 1) + (src_y >> 1) * cr_pitch;

    /* Steps after a row pair of a 16 or 32 column block, and after a row of blocks. */
    luma_advance = luma_pitch - width;
    luma_advance16 = luma_pitch - 16;
    alpha_advance16 = alpha_pitch - 16;
    cb_advance16 = cb_pitch - 8;
    luma_row = luma_advance + (width & 15);
    last_x = width + src_x - 1;
    alpha_row = alpha_pitch - width + (width & 15);
    cr_advance16 = cr_pitch - 8;
    luma_advance32 = luma_pitch - 32;
    alpha_advance32 = alpha_pitch - 32;
    dest_row = pitch - width * (block_bytes >> 4) + (width & 15) * (block_bytes >> 4);
    cb_row = cb_pitch - (width >> 1) + ((width & 15) >> 1);
    cr_row = cr_pitch - (width >> 1) + ((width & 15) >> 1);
    luma_row += luma_pitch * 14;
    alpha_row += alpha_pitch * 14;
    cb_advance32 = cb_pitch - 16;
    cr_advance32 = cr_pitch - 16;
    cb_row += cb_pitch * 7;
    cr_row += cr_pitch * 7;
    marks = mask + mask_pitch * (src_y >> 4) + src_x / 16;
    dest_row += pitch * 14;
    last_y = height + src_y - 1;

    for (y = src_y; y + 15 <= last_y; y += 16) {
        for (x = src_x; x + 31 <= last_x; x += 32) {
            int marked;

            marked = (marks[1] ? 2 : 0) + (marks[0] ? 1 : 0);
            if (mask_field)
                marked |= (marks[mask_field + 1] ? 2 : 0) + (marks[mask_field] ? 1 : 0);
            switch (marked) {
            case 1:
                saved = S;
                for (i = 0; i < 8; i++) {
                    yuv_even_blocks_01FD3AE8(4);
                    NEXT_ROWS(dest_advance16, luma_advance16, alpha_advance16, cb_advance16, cr_advance16)
                }
                S = saved;
                break;
            case 2:
                saved = S;
                NEXT_COLUMNS(16, block_bytes)
                for (i = 0; i < 8; i++) {
                    yuv_even_blocks_01FD3AE8(4);
                    NEXT_ROWS(dest_advance16, luma_advance16, alpha_advance16, cb_advance16, cr_advance16)
                }
                S = saved;
                break;
            case 3:
                saved = S;
                for (i = 0; i < 8; i++) {
                    yuv_even_blocks_01FD3AE8(8);
                    NEXT_ROWS(dest_advance32, luma_advance32, alpha_advance32, cb_advance32, cr_advance32)
                }
                S = saved;
                break;
            }
            NEXT_COLUMNS(32, block_bytes * 2)
            marks += 2;
        }
        if (x + 15 <= last_x) {
            unsigned int marked = marks[0];

            if (mask_field)
                marked |= marks[mask_field];
            ++marks;
            if (marked) {
                int k;

                saved = S;
                for (k = 0; k < 8; k++) {
                    yuv_even_blocks_01FD3AE8(4);
                    NEXT_ROWS(dest_advance16, luma_advance16, alpha_advance16, cb_advance16, cr_advance16)
                }
                S = saved;
            }
            NEXT_COLUMNS(16, block_bytes)
        }
        NEXT_ROWS(dest_row, luma_row, alpha_row, cb_row, cr_row)
        marks += mask_advance;
    }

    /* The columns and rows that do not fill a block of 16. */
    if (width & 15) {
        unsigned int done = width & 0xFFFFFFF0;

        func_01EAB7E0(dest, dest_x + done * scale, dest_y, dest_pitch, planes, src_x + done, src_y, width - done,
                      full_height, flags, format);
    }
    if (height & 15) {
        unsigned int left = full_height - 1;
        unsigned int done = mult64anddiv(height & 0xFFFFFFF0, full_height, height);

        func_01EAB7E0(dest, dest_x, mult64anddiv(done, pitch * plane_pitch, dest_pitch * luma_pitch) + dest_y,
                      dest_pitch, planes, src_x, src_y + done, width, left - done + 1, flags, format);
    }
}
