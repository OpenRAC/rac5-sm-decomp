/*
 * USA boot 0x01EABD20. Convert the marked blocks in a Bink rectangle,
 * then hand any partial right and bottom strips to the edge converter.
 *
 * Pinned USA boot link emits 3480 of 3564 bytes. The first differing word
 * is at +0x0, where the stack frames differ. Reopen by recovering the
 * original saved-state copy and the row-advance temporaries across calls.
 */
typedef struct {
    int state;
    unsigned char *data;
    int pitch;
} BinkPlane;

typedef struct {
    unsigned int pixel_bytes;
    /* The converter helpers use the remaining fields. */
} BinkBlitFormat;

typedef struct {
    unsigned char *destination[2];
    unsigned char *luma[2];
    unsigned char *chroma[2];
    unsigned char *other_luma[2];
    int pitch;
    unsigned char *destination_base;
} BinkBlitState;

extern BinkBlitState S;
extern void (*D_01FD3AE8)(unsigned int groups);

extern void func_01EAB610(unsigned int flags, const int *pitch, unsigned int width,
                          unsigned int height, const BinkBlitFormat *format,
                          int *row_advance);
extern void func_01EAB7E0(unsigned char *destination, unsigned int dest_x, int dest_y,
                          int dest_pitch, const BinkPlane *planes, int source_x,
                          unsigned int source_y, unsigned int width,
                          unsigned int height, unsigned int flags,
                          const BinkBlitFormat *format);
extern unsigned int mult64anddiv(unsigned int a, unsigned int b, unsigned int divisor);

static __inline__ void skip_columns(unsigned int columns, unsigned int output_bytes)
{
    S.destination[0] += output_bytes;
    S.destination[1] += output_bytes;
    S.luma[0] += columns;
    S.luma[1] += columns;
    S.chroma[0] += columns / 2;
    S.chroma[1] += columns / 2;
    S.other_luma[0] += columns;
    S.other_luma[1] += columns;
}

static __inline__ void draw_block(unsigned int width, unsigned int pixel_bytes,
                                  int second_half, int pitch, int luma_pitch,
                                  int other_pitch, const int *chroma_pitch,
                                  int row_advance)
{
    BinkBlitState saved = S;
    unsigned int rows;

    if (second_half)
        skip_columns(16, 16 * pixel_bytes);
    for (rows = 0; rows < 8; ++rows) {
        D_01FD3AE8(width / 4);
        S.destination[0] = S.destination[1] + row_advance;
        S.destination[1] = S.destination[0] + pitch;
        S.luma[0] = S.luma[1] + luma_pitch - width;
        S.luma[1] = S.luma[0] + luma_pitch;
        S.other_luma[0] = S.other_luma[1] + other_pitch - width;
        S.other_luma[1] = S.other_luma[0] + other_pitch;
        S.chroma[0] += chroma_pitch[0] - width / 2;
        S.chroma[1] += chroma_pitch[1] - width / 2;
    }
    S = saved;
}

void func_01EABD20(unsigned char *destination, unsigned int dest_x, int dest_y,
                   int dest_pitch, const unsigned char *map, int map_pitch,
                   const BinkPlane *planes, int source_x, unsigned int source_y,
                   unsigned int width, unsigned int height, unsigned int flags,
                   const BinkBlitFormat *format)
{
    unsigned int mode = flags & 0x70000000;
    unsigned int original_height = height;
    int pitch = dest_pitch;
    int luma_pitch = planes[0].pitch;
    int other_pitch = luma_pitch;
    int chroma_pitch[2];
    int field_map_pitch = 0;
    const BinkPlane *luma = &planes[0];
    const BinkPlane *other = &planes[3];
    const BinkPlane *chroma0;
    const BinkPlane *chroma1;
    int pitch16;
    int dest_advance[2];
    unsigned int horizontal_scale;
    unsigned int pixel_bytes;
    unsigned int full_width = width & ~15U;
    unsigned int full_height;
    int last_x = source_x + width - 1;
    int last_y;
    int y;

    chroma_pitch[0] = planes[2].pitch;
    chroma_pitch[1] = planes[1].pitch;
    if (mode == 0x60000000) {
        source_y >>= 1;
        height >>= 1;
        field_map_pitch = map_pitch;
        map_pitch *= 2;
        pitch *= 2;
        luma_pitch *= 2;
        other_pitch *= 2;
        chroma_pitch[0] *= 2;
        chroma_pitch[1] *= 2;
    }

    S.destination_base = destination;
    S.destination[0] = destination + dest_y * dest_pitch + dest_x * format->pixel_bytes;
    if (mode == 0x20000000 || mode == 0x50000000)
        pitch *= 2;

    pitch16 = pitch;
    func_01EAB610(flags, &pitch16, 16, height, format, &dest_advance[0]);
    func_01EAB610(flags, &pitch, 32, height, format, &dest_advance[1]);
    S.destination[1] = S.destination[0] + pitch;

    horizontal_scale = (mode == 0x30000000 || mode == 0x40000000 ||
                        mode == 0x50000000) ? 2 : 1;
    pixel_bytes = format->pixel_bytes * horizontal_scale;

    if (flags & 0x800) {
        luma = &planes[3];
        other = &planes[0];
    }
    S.luma[0] = luma->data + source_x + source_y * luma_pitch;
    S.luma[1] = S.luma[0] + luma_pitch;
    S.other_luma[0] = other->data + source_x + source_y * other_pitch;
    S.other_luma[1] = S.other_luma[0] + other_pitch;

    chroma0 = &planes[2];
    chroma1 = &planes[1];
    if (flags & 0x10000) {
        int swap = chroma_pitch[0];

        chroma_pitch[0] = chroma_pitch[1];
        chroma_pitch[1] = swap;
        chroma0 = &planes[1];
        chroma1 = &planes[2];
    }
    S.chroma[0] = chroma0->data + ((unsigned int)source_x >> 1) +
                  (source_y >> 1) * chroma_pitch[0];
    S.chroma[1] = chroma1->data + ((unsigned int)source_x >> 1) +
                  (source_y >> 1) * chroma_pitch[1];

    map += (source_y >> 4) * map_pitch + source_x / 16;
    last_y = source_y + height - 1;
    for (y = source_y; y + 15 <= last_y; y += 16) {
        int x = source_x;

        for (; x + 31 <= last_x; x += 32, map += 2) {
            unsigned int marked = (map[0] != 0) | ((unsigned int)(map[1] != 0) << 1);

            if (field_map_pitch)
                marked |= (map[field_map_pitch] != 0) |
                          ((unsigned int)(map[field_map_pitch + 1] != 0) << 1);
            switch (marked) {
            case 1:
                draw_block(16, pixel_bytes, 0, pitch, luma_pitch, other_pitch,
                           chroma_pitch, dest_advance[0]);
                break;
            case 2:
                draw_block(16, pixel_bytes, 1, pitch, luma_pitch, other_pitch,
                           chroma_pitch, dest_advance[0]);
                break;
            case 3:
                draw_block(32, pixel_bytes, 0, pitch, luma_pitch, other_pitch,
                           chroma_pitch, dest_advance[1]);
                break;
            }
            skip_columns(32, 32 * pixel_bytes);
        }
        if (x + 15 <= last_x) {
            unsigned int marked = map[0];

            if (field_map_pitch)
                marked |= map[field_map_pitch];
            if (marked)
                draw_block(16, pixel_bytes, 0, pitch, luma_pitch, other_pitch,
                           chroma_pitch, dest_advance[0]);
            skip_columns(16, 16 * pixel_bytes);
            ++map;
        }

        S.destination[0] = S.destination[1] + pitch * 15 - full_width * pixel_bytes;
        S.destination[1] = S.destination[0] + pitch;
        S.luma[0] = S.luma[1] + luma_pitch * 15 - full_width;
        S.luma[1] = S.luma[0] + luma_pitch;
        S.other_luma[0] = S.other_luma[1] + other_pitch * 15 - full_width;
        S.other_luma[1] = S.other_luma[0] + other_pitch;
        S.chroma[0] += chroma_pitch[0] * 8 - (full_width >> 1);
        S.chroma[1] += chroma_pitch[1] * 8 - (full_width >> 1);
        map += map_pitch - (width >> 4);
    }

    if (width & 15)
        func_01EAB7E0(destination, dest_x + full_width * horizontal_scale,
                      dest_y, dest_pitch, planes, source_x + full_width,
                      source_y, width - full_width, original_height, flags, format);

    if (height & 15) {
        unsigned int converted_rows = mult64anddiv(height & ~15U, original_height, height);
        unsigned int dest_rows = mult64anddiv(converted_rows,
                                             pitch * luma->pitch,
                                             dest_pitch * luma_pitch);
        func_01EAB7E0(destination, dest_x, dest_y + dest_rows, dest_pitch, planes,
                      source_x, source_y + converted_rows, width,
                      original_height - converted_rows, flags, format);
    }
}
