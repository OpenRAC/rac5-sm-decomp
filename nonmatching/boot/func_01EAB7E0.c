/* USA boot, measured December 2026 with pinned and pinned.
 * Linked text is 1248 of 1340 bytes. 331 words differ, first byte +0xC.
 * Confirm the void contract with the format wrappers and trace their callback
 * consumers before retrying the lifetime of the row pointers.
 */

typedef void (*YuvSingleRow)(unsigned int x, unsigned int width);
typedef unsigned int (*YuvEdgeColumns)(unsigned int width, unsigned int x);
typedef void (*YuvBlockColumns)(unsigned int count);

typedef struct {
    unsigned int bytes_per_pixel;
    unsigned int even_alignment;
    YuvBlockColumns even_blocks;
    unsigned int odd_alignment;
    YuvBlockColumns odd_blocks;
    YuvSingleRow single_row;
    YuvEdgeColumns edge_columns;
} YuvFormat;

typedef struct {
    unsigned int unknown_00;
    unsigned int first_luma;
    unsigned int luma_pitch;
    unsigned int unknown_0c;
    unsigned int first_chroma;
    unsigned int first_chroma_pitch;
    unsigned int unknown_18;
    unsigned int second_chroma;
    unsigned int second_chroma_pitch;
    unsigned int unknown_24;
    unsigned int second_luma;
} YuvPlanes;

typedef struct {
    unsigned int dst, dst_next;
    unsigned int luma, luma_next;
    unsigned int chroma, chroma_other;
    unsigned int luma_other, luma_other_next;
} YuvRows;

extern YuvRows S;
extern unsigned int D_01EFB084;
extern YuvSingleRow D_01FD3AD0;
extern YuvEdgeColumns D_01FD3AD4;
extern unsigned int D_01FD3ADC;
extern YuvBlockColumns D_01FD3AE8;
extern YuvBlockColumns D_01FD3AEC;

extern void func_01EAB610(unsigned int flags, unsigned int *pitch,
                          unsigned int width, unsigned int height,
                          const YuvFormat *format, unsigned int *advance);

static __inline__ void advance_rows(unsigned int dst_advance, unsigned int pitch,
                                    unsigned int luma_advance, unsigned int luma_pitch,
                                    unsigned int other_advance, unsigned int other_pitch,
                                    unsigned int chroma_advance,
                                    unsigned int other_chroma_advance,
                                    int paired)
{
    unsigned int dst = (paired ? S.dst_next : S.dst) + dst_advance;
    unsigned int luma = (paired ? S.luma_next : S.luma) + luma_advance;
    unsigned int other = (paired ? S.luma_other_next : S.luma_other) + other_advance;

    S.dst_next = dst + pitch;
    S.luma_next = luma + luma_pitch;
    S.luma_other_next = other + other_pitch;
    S.chroma += chroma_advance;
    S.chroma_other += other_chroma_advance;
    S.dst = dst;
    S.luma = luma;
    S.luma_other = other;
}

void func_01EAB7E0(unsigned int dst, unsigned int dst_x, unsigned int dst_y,
                   unsigned int dst_pitch, const YuvPlanes *planes,
                   unsigned int src_x, unsigned int src_y, unsigned int width,
                   unsigned int height, unsigned int flags, const YuvFormat *format)
{
    unsigned int mode = flags & 0x70000000U;
    unsigned int pitch = dst_pitch;
    unsigned int luma_pitch = planes->luma_pitch;
    unsigned int other_pitch = luma_pitch;
    unsigned int chroma_pitch = planes->second_chroma_pitch;
    unsigned int other_chroma_pitch = planes->first_chroma_pitch;
    unsigned int dst_advance, luma_advance, other_advance;
    unsigned int chroma_advance, other_chroma_advance;
    unsigned int first_columns;
    int row, last_row;

    if (mode == 0x60000000U) {
        pitch <<= 1;
        luma_pitch <<= 1;
        other_pitch = luma_pitch;
        chroma_pitch <<= 1;
        other_chroma_pitch <<= 1;
        src_y >>= 1;
        height >>= 1;
    }

    D_01EFB084 = dst;
    if (format->bytes_per_pixel == 2) {
        if ((dst & 3) == 2) {
            dst &= ~3U;
            ++dst_x;
        }
    } else if (format->bytes_per_pixel == 3) {
        if (((dst - 3) & 3) == 0) {
            dst -= 3;
            ++dst_x;
        } else if (((dst - 6) & 3) == 0) {
            dst -= 6;
            dst_x += 2;
        } else if (((dst - 9) & 3) == 0) {
            dst -= 9;
            dst_x += 3;
        }
    }

    S.dst = dst + dst_y * dst_pitch + dst_x * format->bytes_per_pixel;
    if (mode == 0x20000000U || mode == 0x50000000U)
        pitch <<= 1;
    func_01EAB610(flags, &pitch, width, height, format, &dst_advance);
    S.dst_next = S.dst + pitch;

    if (flags & 0x800) {
        S.luma = planes->second_luma;
        S.luma_other = planes->first_luma;
    } else {
        S.luma = planes->first_luma;
        S.luma_other = planes->second_luma;
    }
    S.luma += src_x + src_y * luma_pitch;
    S.luma_other += src_x + src_y * other_pitch;
    S.luma_next = S.luma + luma_pitch;
    S.luma_other_next = S.luma_other + other_pitch;

    if (flags & 0x10000) {
        unsigned int pitch_swap = chroma_pitch;
        S.chroma = planes->first_chroma;
        S.chroma_other = planes->second_chroma;
        chroma_pitch = other_chroma_pitch;
        other_chroma_pitch = pitch_swap;
    } else {
        S.chroma = planes->second_chroma;
        S.chroma_other = planes->first_chroma;
    }
    S.chroma += (src_x >> 1) + (src_y >> 1) * chroma_pitch;
    S.chroma_other += (src_x >> 1) + (src_y >> 1) * other_chroma_pitch;

    luma_advance = luma_pitch - width;
    other_advance = other_pitch - width;
    chroma_advance = chroma_pitch - (width >> 1);
    other_chroma_advance = other_chroma_pitch - (width >> 1);
    if ((width & 1) && (src_x & 1)) {
        --chroma_advance;
        --other_chroma_advance;
    }

    row = src_y;
    last_row = (int)(src_y + height - 1);
    if ((row & 1) && row <= last_row) {
        ++row;
        D_01FD3AD0(src_x, width);
        /* The leading single-row callback advances the current row pointers. */
        advance_rows(dst_advance, pitch, luma_advance, luma_pitch,
                     other_advance, other_pitch, chroma_advance, other_chroma_advance, 0);
    }

    first_columns = -dst_x & 3;
    if (width < first_columns)
        first_columns = width;
    while (row < last_row) {
        unsigned int x = src_x;
        unsigned int columns = width;
        unsigned int blocks;

        if (first_columns != 0) {
            columns -= first_columns;
            x = D_01FD3AD4(first_columns, src_x);
        }
        blocks = (columns & ~D_01FD3ADC) >> 2;
        columns -= blocks * 4;
        if (blocks != 0) {
            if (x & 1)
                D_01FD3AEC(blocks);
            else
                D_01FD3AE8(blocks);
        }
        if (columns != 0)
            D_01FD3AD4(columns, x + blocks * 4);

        row += 2;
        advance_rows(dst_advance, pitch, luma_advance, luma_pitch,
                     other_advance, other_pitch, chroma_advance, other_chroma_advance, 1);
    }

    if (row <= last_row)
        D_01FD3AD0(src_x, width);
}
