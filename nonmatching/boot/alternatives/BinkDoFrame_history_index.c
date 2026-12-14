/* USA BOOT 0x01EA61D0. Reconstructed from the retail program.
 * Reload the history index between writes and keep the previous index
 * for timestamp correction. Missing audio tracks return -1. Capture the
 * decoded byte count before disabling interrupts for the buffer update.
 * Pinned -O2 -G0, pinned GNU as and isolated SN link reproduce 1552 of
 * 1552 bytes; 341 words still differ, from +0x04. Retail keeps the video
 * object in s3 where this source uses s2, so the prologue save order and
 * every base derived from it diverge.
 * Parked after three attempts on the allocation class: a single ring
 * pointer, a chunk-first test order, and a reordered local declaration
 * each reproduce the same 341 words at the same offsets.
 * Reopen only with evidence that the retail prologue saves s3 before s2
 * for a reason other than allocation, for example a shorter lifetime of
 * the video parameter across the history block. No matching credit.
 */
/* SCUS_976.15 Bink frame decode and sound ring update. */
typedef unsigned int U32;

typedef struct BinkIO BinkIO;
struct BinkIO {
    unsigned char unused00[0x10];
    int (*idle)(BinkIO *);
    unsigned char unused14[0x0c];
    U32 failed;
    U32 synchronous;
    unsigned char unused28[4];
    U32 working;
    unsigned char unused30[4];
    U32 read_time;
    U32 idle_time;
    U32 fill_time;
    unsigned char unused40[8];
    U32 capacity;
    U32 available;
};

typedef struct {
    unsigned char unused00[0x28];
    U32 capacity;
    unsigned char *start;
    unsigned char *end;
    unsigned char *write;
    unsigned char *read;
    void *decoder;
    U32 buffered;
    unsigned char unused44[0x138];
} BinkSound;

typedef struct Bink {
    unsigned char unused00[0x0c];
    U32 frame;
    U32 decoded_frame;
    unsigned char unused14[8];
    U32 read_error;
    U32 open_flags;
    U32 file_flags;
    unsigned char unused28[0x8c];
    U32 blit_flags;
    void *planes;
    unsigned char *mask;
    U32 mask_pitch;
    U32 mask_bytes;
    unsigned char unusedc8[8];
    int file_track_count;
    U32 min_io_size;
    unsigned char unusedd8[0x0c];
    const unsigned char *frame_data;
    U32 preloaded;
    const U32 *frame_offsets;
    BinkIO io;
    unsigned char unused140[0xb4];
    U32 io_callback;
    unsigned char unused1f8[0x4c];
    int *selected_tracks;
    unsigned char unused248[0x10];
    U32 elapsed_frames;
    U32 first_decode_time;
    U32 decode_start_time;
    U32 decode_end_time;
    U32 start_time;
    U32 first_frame;
    unsigned char unused270[4];
    U32 time_before_decode;
    unsigned char unused278[0x10];
    U32 sound_enabled;
    U32 video_enabled;
    unsigned char unused290[4];
    U32 video_time;
    U32 sound_time;
    U32 field29c;
    unsigned char unused2a0[4];
    U32 original_rate;
    U32 original_divisor;
    int history_count;
    int history_index;
    U32 *history_timer;
    U32 *history_sound;
    U32 *history_video;
    U32 *history29c;
    U32 *history_read;
    U32 *history_idle;
    U32 *history_fill;
    unsigned char unused2d0[4];
    U32 last_frame;
    unsigned char unused2d8[4];
    U32 restart_clock;
    U32 changed_blocks;
    unsigned char unused2e4[4];
    int sound_count;
    unsigned char unused2ec[4];
    BinkSound *sound;
    U32 request_skip;
    U32 skipped;
    unsigned char unused2fc[4];
    U32 expand_state[9];
    unsigned char unused324[4];
    U32 clock_adjust;
    unsigned char unused32c[4];
    U32 timing_state;
    unsigned char unused334[0x0c];
    U32 sound_callback;
} Bink;

extern int D_01EFAF84;
extern int D_01EFAF88;
extern U32 RADTimerRead(void);
extern U32 mult64anddiv(U32, U32, U32);
extern int BinkSetSoundOnOff(Bink *, int);
extern void func_1EA4530(Bink *);
extern void RADCB_suspend_callback(int, void *);
extern int RADCB_try_to_suspend_callback(int, void *);
extern void RADCB_resume_callback(int, void *);
extern void RADCB_idle_on_callbacks(void);
extern void BinkAudioDecompress(void *, unsigned char **, U32 *, const unsigned char *,
                                const unsigned char **);
extern int DIntr(void);
extern int EIntr(void);
extern void radmemcpy(void *, const void *, U32);
extern void radmemset(void *, int, U32);
extern U32 ExpandBink(void *, unsigned char *, U32, const unsigned char *, U32, U32 *, U32, U32);

static __inline__ int selected_track(Bink *video, int file_track)
{
    int track;

    for (track = 0; track < video->sound_count; ++track)
        if (video->selected_tracks[track] == file_track)
            return track;
    return -1;
}

static __inline__ void add_buffered(U32 *buffered, U32 bytes)
{
    int was_enabled = DIntr();
    *buffered += bytes;
    if (was_enabled)
        EIntr();
}

int BinkDoFrame(Bink *video)
{
    const unsigned char *cursor;
    U32 after_sound;
    U32 after_video;
    int old_history_index;
    int file_track;
    int suspended = 0;

    if (!video || video->last_frame == video->frame)
        return 0;
    if (video->restart_clock) {
        video->restart_clock = 0;
        if (video->sound_enabled) {
            BinkSetSoundOnOff(video, 0);
            BinkSetSoundOnOff(video, 1);
        }
        video->start_time = 0;
        video->timing_state = 0;
        video->clock_adjust = 0;
    }

    video->skipped = 0;
    video->io.working = 1;
    video->decode_start_time = RADTimerRead();
    old_history_index = video->history_index;
    video->history_index = old_history_index - 1;
    if (video->history_index < 0)
        video->history_index = video->history_count - 1;
    video->history_timer[video->history_index] = video->decode_start_time;
    video->history_video[video->history_index] = video->video_time;
    video->history_sound[video->history_index] = video->sound_time;
    video->history29c[video->history_index] = video->field29c;
    video->history_read[video->history_index] = video->io.read_time;
    video->history_idle[video->history_index] = video->io.idle_time;
    video->history_fill[video->history_index] = video->io.fill_time;
    if (!video->first_decode_time) {
        U32 duration = mult64anddiv(1000, video->original_divisor, video->original_rate);
        video->history_timer[old_history_index] = video->decode_start_time - duration;
        video->io.fill_time = 0;
        video->io.idle_time = 0;
        video->first_decode_time = video->decode_start_time;
    } else if (video->sound_count) {
        func_1EA4530(video);
    }

    video->time_before_decode = video->decode_start_time;
    cursor = video->frame_data;
    if (video->io.failed)
        video->read_error = 1;
    if (video->read_error)
        return 1;

    for (file_track = 0; file_track < video->file_track_count; ++file_track) {
        U32 chunk = *(const U32 *)cursor;
        int track;

        cursor += 4;
        track = selected_track(video, file_track);
        if (track != -1 && chunk) {
            U32 remaining = *(const U32 *)cursor;
            const unsigned char *compressed = cursor + 4;

            if (!suspended) {
                suspended = 1;
                RADCB_suspend_callback(D_01EFAF88, &video->sound_callback);
            }
            while (remaining) {
                BinkSound *ring = &video->sound[track];
                U32 free_bytes = ring->capacity - ring->buffered;
                unsigned char *pcm;
                U32 pcm_bytes;
                U32 contiguous;
                int was_enabled;

                BinkAudioDecompress(ring->decoder, &pcm, &pcm_bytes, compressed, &compressed);
                if (pcm_bytes > remaining)
                    pcm_bytes = remaining;
                remaining -= pcm_bytes;

                if (free_bytes < pcm_bytes) {
                    U32 discarded = pcm_bytes - free_bytes;
                    ring = &video->sound[track];
                    ring->read += discarded;
                    was_enabled = DIntr();
                    ring->buffered -= discarded;
                    if (was_enabled)
                        EIntr();
                    ring = &video->sound[track];
                    if (ring->read > ring->end)
                        ring->read -= ring->capacity;
                }
                ring = &video->sound[track];
                add_buffered(&ring->buffered, pcm_bytes);

                ring = &video->sound[track];
                contiguous = ring->end - ring->write;
                if (contiguous < pcm_bytes) {
                    if (contiguous) {
                        radmemcpy(ring->write, pcm, contiguous);
                        pcm_bytes -= contiguous;
                        pcm += contiguous;
                    }
                    radmemcpy(video->sound[track].start, pcm, pcm_bytes);
                    ring = &video->sound[track];
                    ring->write = ring->start + pcm_bytes;
                } else {
                    radmemcpy(ring->write, pcm, pcm_bytes);
                    video->sound[track].write += pcm_bytes;
                }
            }
        }
        cursor += chunk;
    }
    if (suspended)
        RADCB_resume_callback(D_01EFAF88, &video->sound_callback);

    after_sound = RADTimerRead();
    if (video->video_enabled && video->planes) {
        if (!video->request_skip)
            radmemset(video->mask, 0, video->mask_bytes);
        if (!video->preloaded && !video->io.synchronous) {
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
        video->changed_blocks = ExpandBink(video->planes, video->mask, video->mask_pitch, cursor,
            video->frame_offsets[video->frame - 1] & 1, video->expand_state,
            video->open_flags, video->file_flags);
    }
    if (video->sound_count)
        func_1EA4530(video);
    video->blit_flags = 0xffffffff;
    ++video->elapsed_frames;
    if (!video->start_time) {
        video->start_time = RADTimerRead();
        video->timing_state = 0;
        video->first_frame = video->elapsed_frames - 1;
    }
    after_video = RADTimerRead();
    video->sound_time += after_sound - video->decode_start_time;
    video->video_time += after_video - after_sound;
    video->decoded_frame = video->frame;
    video->io.working = 0;
    video->decode_end_time = after_video;
    video->last_frame = video->frame;
    return 0;
}
