/* USA boot 0x01EA5B40. Isolated gnu-ee-trial/ps2eeas body 1440 bytes.
 * First differing word at +0x0.
 * Recover the original two format dispatch regions and keep the eight YUV call sites while
 * checking spill and stack-slot placement.
 */
/* SCUS_976.15 Bink rectangle clipping, timed skip and YUV dispatch. */
typedef unsigned int U32;

typedef struct {
    unsigned char unused00[0x14];
    U32 selected;
    struct {
        unsigned char fields00[0x28];
        void *alpha;
        unsigned char fields2c[4];
    } planes[2];
} BinkPlanes;

typedef struct {
    unsigned char unused00[0x6c];
    U32 clock_scale;
} BinkSound;

typedef struct BinkIO BinkIO;
struct BinkIO {
    unsigned char unused00[0x10];
    int (*idle)(BinkIO *);
    unsigned char unused14[0x10];
    U32 synchronous;
    unsigned char unused28[4];
    U32 working;
    unsigned char unused30[0x18];
    U32 capacity;
    U32 available;
};

typedef struct Bink {
    U32 width;
    U32 height;
    unsigned char unused08[0x0c];
    U32 frame_rate;
    U32 frame_rate_div;
    unsigned char unused1c[4];
    U32 open_flags;
    unsigned char unused24[0x94];
    BinkPlanes *planes;
    int mask;
    int mask_pitch;
    unsigned char unusedc4[0x10];
    U32 min_io_size;
    unsigned char unusedd8[4];
    U32 paused;
    unsigned char unusede0[8];
    U32 preloaded;
    unsigned char unusedec[4];
    BinkIO io;
    unsigned char unused140[0xb4];
    unsigned int io_callback;
    unsigned char unused1f8[0x44];
    U32 expanded_width;
    U32 expanded_height;
    unsigned char unused244[0x14];
    U32 elapsed_frames;
    unsigned char unused25c[0x0c];
    U32 start_time;
    U32 first_frame;
    U32 late_threshold;
    unsigned char unused274[0x5c];
    U32 blit_flags;
    unsigned char unused2d4[0x0c];
    U32 changed_blocks;
    U32 full_blit_threshold;
    U32 sound_count;
    unsigned char unused2ec[4];
    BinkSound *sound;
    U32 request_skip;
    U32 skipped;
    U32 skipped_count;
    unsigned char unused300[0x24];
    U32 consecutive_late;
    U32 clock_adjust;
    unsigned char unused32c[4];
    U32 timing_state;
} Bink;

extern int D_01EFAF84;
extern U32 mult64anddiv(U32, U32, U32);
extern U32 mult64andshift(U32, U32, U32);
extern U32 RADTimerRead(void);
extern int RADCB_try_to_suspend_callback(int, void *);
extern void RADCB_resume_callback(int, void *);
extern void RADCB_idle_on_callbacks(void);
extern void YUV_init(int);

extern int YUV_blit_32bpp(int, int, int, int, int, int, int, int, int, int);
extern int YUV_blit_32abpp(int, int, int, int, int, int, int, int, int, int);
extern int YUV_blit_16bpp(int, int, int, int, int, int, int, int, int, int);
extern int YUV_blit_16a1bpp(int, int, int, int, int, int, int, int, int, int);
extern int YUV_blit_32bpp_mask(int, int, int, int, int, int, int, int, int, int, int, int);
extern int YUV_blit_32abpp_mask(int, int, int, int, int, int, int, int, int, int, int, int);
extern int YUV_blit_16bpp_mask(int, int, int, int, int, int, int, int, int, int, int, int);
extern int YUV_blit_16a1bpp_mask(int, int, int, int, int, int, int, int, int, int, int, int);

int BinkCopyToBufferRect(Bink *video, unsigned char *dest, int pitch, U32 dest_height,
                         int dest_x, int dest_y, U32 src_x, U32 src_y,
                         U32 width, U32 height, U32 flags)
{
    U32 x;
    U32 y;
    U32 format;
    int skipped_for_timing = 0;

    if (!video || !dest || !video->planes)
        return 0;

    x = mult64anddiv(src_x, video->expanded_width, video->width);
    width = mult64anddiv(width, video->expanded_width, video->width);
    y = mult64anddiv(src_y, video->expanded_height, video->height);
    height = mult64anddiv(height, video->expanded_height, video->height);
    if (x >= video->expanded_width)
        x = video->expanded_width;
    if (y >= video->expanded_height)
        y = video->expanded_height;
    if (x + width > video->expanded_width)
        width = video->expanded_width - x;
    if (y + height > video->expanded_height)
        height = video->expanded_height - y;
    if (!width || !height || video->skipped)
        return video->skipped;

    flags |= video->open_flags & 0x70030000;
    video->io.working = 1;
    if (!video->planes->planes[0].alpha)
        flags &= ~0x800;
    format = flags & 15;
    YUV_init(format);

    if (pitch < 0) {
        dest += (int)((U32)pitch - (U32)pitch * (dest_height - (U32)dest_y));
        dest_y = 0;
    }

    if (video->sound_count && video->frame_rate && !video->paused) {
        U32 now;
        U32 expected;
        U32 elapsed;

        if (!video->start_time) {
            video->start_time = RADTimerRead();
            video->timing_state = 0;
            video->first_frame = video->elapsed_frames - 1;
        }
        now = RADTimerRead();
        expected = mult64anddiv((video->elapsed_frames - video->first_frame) * 1000,
                                video->frame_rate_div, video->frame_rate);
        expected = mult64andshift(expected, video->sound->clock_scale, 16);
        elapsed = now - (video->start_time + video->clock_adjust);
        if (elapsed < expected) {
            video->request_skip = 0;
        } else if (elapsed - expected > video->late_threshold) {
            if (++video->consecutive_late < 4) {
                if (!((flags | video->open_flags) & 0x80000)) {
                    video->request_skip = 1;
                    video->io.working = 0;
                    ++video->skipped_count;
                    video->skipped = 1;
                    return 1;
                }
                skipped_for_timing = 1;
            } else {
                video->consecutive_late = 0;
            }
        } else {
            video->consecutive_late = 0;
            video->request_skip = 0;
        }
    }

    if (!video->preloaded && !video->io.synchronous && !(flags & 0x200000)) {
        U32 fill_target = video->min_io_size;
        if (fill_target >= video->io.capacity)
            fill_target = video->io.capacity;
        if (video->io.available < ((fill_target * 3) >> 2)) {
            if (RADCB_try_to_suspend_callback(D_01EFAF84, &video->io_callback)) {
                video->io.idle(&video->io);
                RADCB_resume_callback(D_01EFAF84, &video->io_callback);
            } else if (!(video->open_flags & 0x8000000)) {
                RADCB_idle_on_callbacks();
            }
        }
    }
    video->blit_flags = flags;

    if (format == 3 || format == 5 || format == 8 || format == 9) {
        BinkPlanes *planes = video->planes;
        int source_planes = (int)&planes->planes[planes->selected];
        int destination = (int)dest;
        int alpha = planes->planes[0].alpha != 0;

        if ((int)flags < 0 || video->changed_blocks < video->full_blit_threshold) {
            if (format == 5 && alpha)
                YUV_blit_32abpp(destination, dest_x, dest_y, pitch, source_planes, x, y, width, height, flags);
            else if (format == 8 && alpha)
                YUV_blit_16a1bpp(destination, dest_x, dest_y, pitch, source_planes, x, y, width, height, flags);
            else if (format == 8 || format == 9)
                YUV_blit_16bpp(destination, dest_x, dest_y, pitch, source_planes, x, y, width, height, flags);
            else
                YUV_blit_32bpp(destination, dest_x, dest_y, pitch, source_planes, x, y, width, height, flags);
        } else {
            int mask = video->mask;
            int mask_pitch = video->mask_pitch;
            if (format == 5 && alpha)
                YUV_blit_32abpp_mask(destination, dest_x, dest_y, pitch, mask, mask_pitch,
                                     source_planes, x, y, width, height, flags);
            else if (format == 8 && alpha)
                YUV_blit_16a1bpp_mask(destination, dest_x, dest_y, pitch, mask, mask_pitch,
                                      source_planes, x, y, width, height, flags);
            else if (format == 8 || format == 9)
                YUV_blit_16bpp_mask(destination, dest_x, dest_y, pitch, mask, mask_pitch,
                                    source_planes, x, y, width, height, flags);
            else
                YUV_blit_32bpp_mask(destination, dest_x, dest_y, pitch, mask, mask_pitch,
                                    source_planes, x, y, width, height, flags);
        }
    }
    video->io.working = 0;
    return skipped_for_timing;
}
