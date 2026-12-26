/* RAC5 role
 * Symbol: func_01EAB610
 * Name: PrepareColorConversion
 * Kind: descriptive
 * Subsystem: RAD video / Color conversion
 * Confidence: high
 * Behavior: Prepares one color conversion of a video frame. It stores the
 *   row pitch in S, swaps the red with the blue table and the two green tables
 *   when flag 0x10000 asks for another order than the last call, stores the
 *   converter functions of the pixel format, and derives the column group
 *   width and mask from the larger of the two shifts of the format. It returns
 *   through row_advance the bytes from the end of one converted row to the
 *   next one.
 * Evidence: func_01EAB7E0 and func_01EABD20 call it before they convert. The
 *   format records are those of the YUV_blit functions, and YUVTables is filled
 *   by YUV_init. Callers also pass the height, which is not read; the use of
 *   D_01FD3AE4, which is cleared here, is not established. The factors that
 *   YUV_init gives to the tables, 2.018 and 0.391 for the byte at S + 0x10 and
 *   1.596 and 0.814 for the one at S + 0x14, are those of Cb and Cr. Flag
 *   0x10000 exchanges the planes together with the tables; BinkOpen sets it for
 *   the older formats BIKf and BIKg, and the films of the game are BIKi.
 * Scope: SCUS_976.15, BOOT 0x01EAB610, one placement
 */

/* USA boot 0x01EAB610, 464 bytes. The names yuv_*_01FD3AD0 to yuv_*_01FD3AEC
 * are descriptive: the game has no symbols for these words.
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
extern int YUVTables[4][256];

extern int D_01EFC0D0;
extern void (*yuv_one_row_01FD3AD0)(unsigned int x, unsigned int width);
extern unsigned int (*yuv_edge_columns_01FD3AD4)(unsigned int width, unsigned int x);
extern unsigned int yuv_column_width_01FD3AD8;
extern unsigned int yuv_column_mask_01FD3ADC;
extern unsigned int yuv_column_shift_01FD3AE0;
extern int D_01FD3AE4;
extern void (*yuv_even_blocks_01FD3AE8)(unsigned int groups);
extern void (*yuv_odd_blocks_01FD3AEC)(unsigned int groups);

static inline void swap_table(int *a, int *b)
{
    int n = 256;

    do {
        int t = *a;

        *a++ = *b;
        *b++ = t;
    } while (--n);
}

void func_01EAB610(unsigned int flags, const int *pitch, unsigned int width, unsigned int height,
                   const YuvFormat *format, int *row_advance)
{
    D_01FD3AE4 = 0;
    S.pitch = *pitch;
    if (flags & 0x10000) {
        if (D_01EFC0D0 != 1) {
            D_01EFC0D0 = 1;
            swap_table(YUVTables[3], YUVTables[0]);
            swap_table(YUVTables[1], YUVTables[2]);
        }
    } else {
        if (D_01EFC0D0 != 0) {
            D_01EFC0D0 = 0;
            swap_table(YUVTables[3], YUVTables[0]);
            swap_table(YUVTables[1], YUVTables[2]);
        }
    }

    *row_advance = *pitch - width * format->pixel_bytes;
    yuv_one_row_01FD3AD0 = format->single_row;
    yuv_edge_columns_01FD3AD4 = format->edge_columns;
    yuv_even_blocks_01FD3AE8 = format->even_blocks;
    yuv_odd_blocks_01FD3AEC = format->odd_blocks;
    yuv_column_shift_01FD3AE0 = format->even_shift > format->odd_shift ? format->even_shift : format->odd_shift;
    yuv_column_width_01FD3AD8 = 1 << yuv_column_shift_01FD3AE0;
    yuv_column_mask_01FD3ADC = yuv_column_width_01FD3AD8 - 1;
}
