/* USA boot 0x01EA4870. Isolated gnu-ee-trial/ps2eeas body 4480 bytes.
 * First differing word at +0x4.
 * Recover original stack lifetimes of the 0x388 initialization descriptor and 0x78 plane table,
 * then verify allocation and IO-failure paths against the callback implementations.
 */
/* SCUS_976.15 Bink stream construction, buffering and audio registration. */
typedef unsigned int U32;
typedef struct Bink Bink;
typedef struct BinkIO BinkIO;
typedef struct BinkSound BinkSound;

struct BinkIO {
    U32 (*read_header)(BinkIO *, int, void *, U32);
    U32 (*read_frame)(BinkIO *, U32, U32, void *, U32);
    U32 (*buffer_size)(BinkIO *, U32);
    void (*set_buffer)(BinkIO *, void *, U32, U32, int);
    int (*idle)(BinkIO *);
    void (*close)(BinkIO *);
    U32 field18;
    Bink *owner;
    U32 failed;
    U32 synchronous;
    unsigned char private_state[0xcc];
};

struct BinkSound {
    unsigned char callbacks[0x1c];
    void (*close)(BinkSound *);
    unsigned char fields20[8];
    U32 capacity;
    unsigned char *start;
    unsigned char *end;
    unsigned char *write;
    unsigned char *read;
    void *decoder;
    U32 buffered;
    U32 mono;
    U32 tail_frame;
    U32 prefill;
    unsigned char fields50[8];
    U32 delay;
    unsigned char fields5c[4];
    U32 self_serviced;
    unsigned char fields64[4];
    U32 latency;
    U32 clock_scale;
    unsigned char fields70[0x10c];
};

typedef struct {
    U32 present;
    void *pixels;
    U32 pitch;
} Plane;

typedef struct {
    U32 count;
    U32 luma_width;
    U32 luma_height;
    U32 chroma_width;
    U32 chroma_height;
    U32 selected;
    Plane frame[2][4];
} BinkPlanes;

typedef struct {
    U32 marker;
    U32 file_size;
    int frame_count;
    U32 max_frame_size;
    U32 index_count;
    U32 width;
    U32 height;
    U32 frame_rate;
    U32 frame_rate_div;
    U32 flags;
    U32 tracks;
} BinkHeader;

struct Bink {
    U32 width;
    U32 height;
    int frame_count;
    U32 frame;
    U32 decoded_frame;
    U32 frame_rate;
    U32 frame_rate_div;
    unsigned char fields1c[4];
    U32 open_flags;
    U32 file_flags;
    U32 file_size;
    unsigned char fields2c[0x8c];
    BinkPlanes *planes;
    unsigned char *mask;
    U32 mask_pitch;
    U32 mask_size;
    U32 max_frame_size;
    U32 index_count;
    U32 file_tracks;
    U32 peak_rate;
    int peak_window;
    unsigned char fieldsdc[8];
    const unsigned char *frame_data;
    const unsigned char *preloaded;
    const U32 *frame_offsets;
    BinkIO io;
    const void *io_hooks[4];
    unsigned char fields1f4[0x40];
    void *io_buffer;
    U32 io_capacity;
    U32 expanded_width;
    U32 expanded_height;
    int *tracks;
    const U32 *track_sizes;
    const U32 *track_flags;
    const U32 *track_ids;
    unsigned char fields254[0x1c];
    U32 late_threshold;
    unsigned char fields274[0x14];
    U32 sound_enabled;
    U32 video_enabled;
    U32 allocation;
    unsigned char fields294[0x0c];
    U32 open_time;
    U32 original_rate;
    U32 original_div;
    int history_count;
    int history_index;
    U32 *history[7];
    unsigned char fields2d0[8];
    U32 clock_check;
    U32 restart_clock;
    unsigned char fields2e0[4];
    U32 mask_threshold;
    U32 sound_count;
    unsigned char fields2ec[4];
    BinkSound *sound;
    unsigned char fields2f4[4];
    U32 skipped;
    unsigned char fields2fc[4];
    U32 expand_bundle[9];
    unsigned char fields324[0x1c];
    unsigned char sound_callback[0x40];
    U32 all_key_frames;
    BinkPlanes *owned_planes;
};

typedef int (*BinkOpenIO)(BinkIO *, const void *, U32);
typedef int (*BinkOpenSound)(BinkSound *, U32, U32, U32, U32, Bink *);

extern int BinkFileOpen(BinkIO *, const void *, U32);
extern BinkOpenIO D_01EFAFC0;
extern BinkOpenSound D_01EFAF7C;
extern U32 D_01EFAF98;
extern U32 D_01EFAFA0[];
extern int D_01EFAF8C;
extern U32 D_01FD39C8;
extern int D_01EFAF90;
extern int D_01EFAF94;
extern int D_01EFAF80;
extern int D_01EFAF88;
extern char D_01FD38C8[];
extern const char D_01F21908[];
extern const char D_01F21920[];
extern const char D_01F21938[];
extern const char D_01F21970[];
extern const char D_01F21980[];
extern const char D_01EA7398[], D_01EA73C0[], D_01EA73E8[], D_01EA7410[];
extern const char D_01EA7430[], D_01EA7450[];
extern void radmemset(void *, int, U32);
extern void radmemcpy(void *, const void *, U32);
extern U32 RADTimerRead(void);
extern U32 mult64anddiv(U32, U32, U32);
extern void pushmalloc(void *, U32);
extern int popmalloctotal(void);
extern void *popmalloc(U32);
extern void radfree(void *);
extern void ExpandBundleSizes(U32 *, U32);
extern void func_1EA4530(Bink *);
extern void *BinkAudioDecompressOpen(U32, U32, U32);
extern int RADCB_allocate_handler(int);
extern void RADCB_resume_handler(int);
extern void RADCB_register_callback(int, void *, const void *, const void *);

static __inline__ void copy_error(const char *message)
{
    char *out = D_01FD38C8;
    while ((*out++ = *message++) != 0) {
    }
}

Bink *BinkOpen(const void *input, U32 flags)
{
    Bink initial;
    BinkHeader header;
    Bink *video;
    U32 requested_tracks;
    U32 requested_rate;
    U32 requested_div;
    U32 now;
    U32 i;
    U32 j;
    int window;
    int io_flags;
    int from_memory = (flags & 0x4000000) != 0;

    if (!(flags & 0x4000)) {
        D_01EFAF98 = 1;
        D_01EFAFA0[0] = 0;
    }
    radmemset(&initial, 0, sizeof initial);
    initial.open_time = RADTimerRead();
    D_01FD38C8[0] = 0;

    if (from_memory) {
        radmemcpy(&header, input, sizeof header);
    } else {
        BinkOpenIO open_io = BinkFileOpen;
        if ((flags & 0x2000000) && D_01EFAFC0)
            open_io = D_01EFAFC0;
        D_01EFAFC0 = 0;
        if (!open_io(&initial.io, input, flags)) {
            if (!D_01FD38C8[0])
                copy_error(D_01F21908);
            return 0;
        }
        initial.io.read_header(&initial.io, 0, &header, sizeof header);
    }

    if ((header.marker != 0x664b4942 && header.marker != 0x674b4942 &&
         header.marker != 0x684b4942 && header.marker != 0x694b4942) ||
        initial.io.failed) {
        copy_error(D_01F21920);
        goto close_io;
    }
    if (!header.frame_count) {
        copy_error(D_01F21938);
        goto close_io;
    }

    initial.width = initial.expanded_width = header.width;
    initial.height = initial.expanded_height = header.height;
    initial.open_flags = (flags & 0x8fffffff) | (header.flags & 0x20000);
    if (!(header.flags & 0x100000))
        initial.open_flags &= ~0x100000;
    if (header.marker == 0x664b4942 || header.marker == 0x674b4942)
        initial.open_flags |= 0x18000;
    else if (header.marker == 0x684b4942)
        initial.open_flags |= 0x8000;
    initial.frame_count = header.frame_count;
    initial.index_count = header.index_count;
    initial.file_flags = header.flags;

    requested_rate = header.frame_rate;
    requested_div = header.frame_rate_div;
    if ((flags & 0x1000) && D_01EFAF8C != -1) {
        requested_rate = D_01EFAF8C;
        D_01EFAF8C = -1;
        requested_div = D_01FD39C8;
    }
    initial.frame_rate = requested_rate;
    initial.frame_rate_div = requested_div;
    initial.original_rate = header.frame_rate;
    initial.original_div = header.frame_rate_div;
    initial.history_count = (header.frame_rate + (header.frame_rate_div >> 1)) / header.frame_rate_div;
    if (!initial.history_count)
        initial.history_count = 1;
    initial.file_size = header.file_size;
    initial.file_tracks = header.tracks;
    initial.max_frame_size = header.max_frame_size;
    initial.mask_pitch = (header.width + 15) >> 4;
    initial.mask_size = initial.mask_pitch * ((header.height + 15) >> 4);
    initial.mask_threshold = initial.mask_size >> 2;

    pushmalloc(&initial.mask, initial.mask_size + 16);
    pushmalloc(&initial.history[0], initial.history_count * 4);
    pushmalloc(&initial.history[1], initial.history_count * 4);
    pushmalloc(&initial.history[2], initial.history_count * 4);
    pushmalloc(&initial.history[3], initial.history_count * 4);
    pushmalloc(&initial.history[4], initial.history_count * 4);
    pushmalloc(&initial.history[5], initial.history_count * 4);
    pushmalloc(&initial.history[6], initial.history_count * 4);
    requested_tracks = D_01EFAF98;
    pushmalloc(&initial.sound, (requested_tracks ? requested_tracks : 1) * sizeof *initial.sound);
    pushmalloc(&initial.tracks, D_01EFAF98 * 4);
    ExpandBundleSizes(initial.expand_bundle, (initial.width + 15) & ~15);
    pushmalloc(&initial.expand_bundle[0], initial.expand_bundle[0]);
    pushmalloc(&initial.expand_bundle[1], initial.expand_bundle[1]);
    pushmalloc(&initial.expand_bundle[2], initial.expand_bundle[2]);
    pushmalloc(&initial.expand_bundle[3], initial.expand_bundle[3]);
    pushmalloc(&initial.expand_bundle[4], initial.expand_bundle[4]);
    pushmalloc(&initial.expand_bundle[5], initial.expand_bundle[5]);
    pushmalloc(&initial.expand_bundle[6], initial.expand_bundle[6]);
    pushmalloc(&initial.expand_bundle[7], initial.expand_bundle[7]);
    pushmalloc(&initial.expand_bundle[8], initial.expand_bundle[8]);
    if (!from_memory) {
        pushmalloc(&initial.frame_offsets, (initial.index_count + 1) * 4);
        pushmalloc(&initial.track_sizes, initial.file_tracks * 4);
        pushmalloc(&initial.track_flags, initial.file_tracks * 4);
        pushmalloc(&initial.track_ids, initial.file_tracks * 4);
    }

    initial.allocation += popmalloctotal() + sizeof initial;
    video = popmalloc(sizeof *video);
    if (!video)
        goto out_of_memory;
    radmemcpy(video, &initial, sizeof initial);

    for (i = 1; i < 7; ++i)
        video->history[i][0] = 0;
    video->io.owner = video;
    if (from_memory) {
        const U32 *tables = (const U32 *)((const unsigned char *)input + sizeof header);
        video->track_sizes = tables;
        video->track_flags = tables + video->file_tracks;
        video->track_ids = tables + video->file_tracks * 2;
        video->frame_offsets = tables + video->file_tracks * 3;
    } else {
        video->io.read_header(&video->io, -1, (void *)video->track_sizes, video->file_tracks * 4);
        video->io.read_header(&video->io, -1, (void *)video->track_flags, video->file_tracks * 4);
        video->io.read_header(&video->io, -1, (void *)video->track_ids, video->file_tracks * 4);
        video->io.read_header(&video->io, -1, (void *)video->frame_offsets, (video->index_count + 1) * 4);
        if (video->io.failed) {
            copy_error(D_01F21980);
            goto close_io;
        }
    }

    video->peak_rate = 0;
    video->peak_window = 0;
    window = video->history_count;
    for (i = 0; (int)i < video->frame_count - window; ++i) {
        U32 span = video->frame_offsets[i + window] - video->frame_offsets[i];
        if (span > video->peak_rate) {
            video->peak_window = i;
            video->peak_rate = span;
        }
    }
    if (!video->peak_rate)
        video->peak_rate = mult64anddiv(video->frame_offsets[video->frame_count] -
            video->frame_offsets[0], window, video->frame_count);
    video->all_key_frames = 1;
    for (i = 0; (int)i < video->frame_count; ++i) {
        if (!(video->frame_offsets[i] & 1)) {
            video->all_key_frames = 0;
            break;
        }
    }

    if (!(flags & 0x400)) {
        BinkPlanes planes;
        int queued = 0;

        planes.count = video->all_key_frames ? 1 : 2;
        planes.luma_width = (video->expanded_width + 7) & ~7;
        planes.luma_height = (video->expanded_height + 7) & ~7;
        planes.chroma_width = (((video->expanded_width + 1) >> 1) + 7) & ~7;
        planes.chroma_height = (((video->expanded_height + 1) >> 1) + 7) & ~7;
        planes.selected = 0;
        for (i = 0; i < planes.count; ++i) {
            Plane *y = &planes.frame[i][0];
            Plane *u = &planes.frame[i][1];
            Plane *v = &planes.frame[i][2];
            Plane *a = &planes.frame[i][3];

            y->present = u->present = v->present = 1;
            a->present = (video->open_flags >> 20) & 1;
            y->pixels = u->pixels = v->pixels = a->pixels = 0;
            y->pitch = u->pitch = v->pitch = a->pitch = 0;

            if (y->present) {
                pushmalloc(&y->pixels, planes.luma_width * planes.luma_height);
                y->pitch = planes.luma_width;
                queued = 1;
            }
            if (u->present) {
                pushmalloc(&u->pixels, planes.chroma_width * planes.chroma_height);
                u->pitch = planes.chroma_width;
                queued = 1;
            }
            if (v->present) {
                pushmalloc(&v->pixels, planes.chroma_width * planes.chroma_height);
                v->pitch = planes.chroma_width;
                queued = 1;
            }
            if (a->present) {
                pushmalloc(&a->pixels, planes.luma_width * planes.luma_height);
                a->pitch = planes.luma_width;
                queued = 1;
            }
        }
        if (planes.count == 1) {
            planes.frame[1][0].pixels = 0;
            planes.frame[1][1].pixels = 0;
            planes.frame[1][2].pixels = 0;
        }
        if (queued) {
            video->allocation += popmalloctotal() + sizeof planes;
            video->owned_planes = popmalloc(sizeof planes);
            if (!video->owned_planes)
                goto free_video;
            video->planes = video->owned_planes;
            radmemcpy(video->planes, &planes, sizeof planes);
        }
    }

    video->io_capacity = video->peak_rate;
    if ((flags & 0x1000000) && D_01EFAF90 != -1) {
        video->io_capacity = D_01EFAF90;
        D_01EFAF90 = -1;
    }
    io_flags = 0;
    if ((flags & 0x400000) && D_01EFAF94 != -1) {
        io_flags = D_01EFAF94;
        D_01EFAF94 = -1;
    }

    if (from_memory) {
        video->preloaded = (const unsigned char *)input + (video->frame_offsets[0] & ~1U);
    } else {
        video->io_capacity = video->io.buffer_size(&video->io, video->io_capacity);
        if (video->io_capacity >= video->file_size * 9 / 10) {
            flags |= 0x2000;
            video->open_flags |= 0x2000;
        }
        if (flags & 0x2000) {
            U32 first = video->frame_offsets[0] & ~1U;
            U32 bytes = video->file_size - (first - 8);
            video->allocation += popmalloctotal() + bytes;
            video->preloaded = popmalloc(bytes);
            if (!video->preloaded) {
                if (video->planes)
                    radfree(video->planes);
                goto free_video;
            }
            video->io.set_buffer(&video->io, 0, 0, video->file_size + 8, io_flags);
            video->io.read_frame(&video->io, 0, first, (void *)video->preloaded, bytes);
            video->io.close(&video->io);
            *(U32 *)((unsigned char *)&video->io + 0x34) = 0;
        } else {
            pushmalloc(&video->frame_data, video->max_frame_size);
            video->allocation += popmalloctotal() + video->io_capacity;
            video->io_buffer = popmalloc(video->io_capacity);
            if (!video->io_buffer)
                video->io_capacity = 0;
            video->io.set_buffer(&video->io, video->io_buffer, video->io_capacity,
                                 video->file_size + 8, io_flags);
        }
    }

    video->mask[video->mask_size] = 0;
    video->frame = -1;
    video->late_threshold = video->frame_rate ?
        mult64anddiv(2000, video->frame_rate_div, video->frame_rate) : 2000;
    video->video_enabled = 1;
    video->skipped = 0;
    if (video->sound_count)
        func_1EA4530(video);
    video->decoded_frame = video->frame;
    now = RADTimerRead();
    if (!video->clock_check)
        video->clock_check = now;
    if (now - video->clock_check >= 300001) {
        video->clock_check = now;
        video->restart_clock = 1;
    }
    if (video->preloaded) {
        video->frame_data = video->preloaded;
    } else {
        U32 first = video->frame_offsets[0] & ~1U;
        video->io.read_frame(&video->io, 0, first, (void *)video->frame_data,
                              (video->frame_offsets[1] & ~1U) - first);
    }
    if (video->sound_count)
        func_1EA4530(video);

    video->frame = 1;
    video->open_time = RADTimerRead() - video->open_time;
    video->sound[0].clock_scale = 0x10000;
    video->sound_count = 0;
    if (video->file_tracks) {
        for (i = 0; i < D_01EFAF98; ++i) {
            for (j = 0; j < video->file_tracks; ++j) {
                if (video->track_ids[j] == D_01EFAFA0[i]) {
                    video->tracks[video->sound_count++] = j;
                    break;
                }
            }
        }
    }
    D_01EFAFA0[0] = 0;
    D_01EFAF98 = 1;

    i = 0;
    while (i < video->sound_count) {
        U32 track = video->tracks[i];
        U32 format = video->track_flags[track];
        U32 rate = format & 0xffff;
        U32 channels = ((format >> 29) & 1) + 1;
        U32 bits = ((format >> 27) & 8) + 8;
        BinkSound *sound = &video->sound[i];

        sound->start = 0;
        if ((format & 0x90000000) && D_01EFAF7C) {
            if (requested_rate && requested_div)
                rate = (U32)(int)((float)rate * (((float)(int)requested_rate * (float)(int)header.frame_rate_div) /
                    ((float)(int)requested_div * (float)(int)header.frame_rate)));
            if (D_01EFAF7C(sound, rate, bits, channels, video->open_flags, video)) {
                U32 capacity;
                if (!sound->delay)
                    sound->delay = -1;
                capacity = (video->track_sizes[video->tracks[i]] + 255) & ~255;
                sound->capacity = capacity;
                video->allocation += popmalloctotal() + capacity;
                sound->start = popmalloc(capacity);
                if (sound->start) {
                    U32 real_format = video->track_flags[video->tracks[i]];
                    U32 prefill;
                    ++D_01EFAF80;
                    sound->end = sound->start + sound->capacity;
                    sound->read = sound->write = sound->start;
                    sound->mono = !(real_format & 0x40000000);
                    prefill = mult64anddiv((rate << ((real_format >> 29) & 1)) << 1,
                                           750 - sound->latency, 1000) & ~3;
                    sound->prefill = prefill > sound->capacity ? sound->capacity : prefill;
                    sound->decoder = BinkAudioDecompressOpen(real_format & 0xffff,
                        ((real_format >> 29) & 1) + 1,
                        (real_format & 0x80000000) ? 0 : (real_format >> 28) & 1);
                    sound->buffered = 0;
                    sound->tail_frame = video->frame_count - (video->original_rate * 3) /
                                        (video->original_div << 2);
                } else {
                    sound->close(sound);
                }
            }
        }
        if (!sound->clock_scale)
            sound->clock_scale = 0x10000;
        if (!sound->start) {
            --video->sound_count;
            radmemcpy(video->tracks + i, video->tracks + i + 1, (video->sound_count - i) * 4);
        } else {
            ++i;
        }
    }

    if (video->sound_count) {
        video->sound_enabled = 1;
        if (!video->sound[0].self_serviced) {
            if (!D_01EFAF88) {
                D_01EFAF88 = RADCB_allocate_handler(-13);
                RADCB_resume_handler(D_01EFAF88);
            }
            RADCB_register_callback(D_01EFAF88, video->sound_callback, D_01EA7430, D_01EA7450);
        }
    }
    video->io_hooks[2] = D_01EA73E8;
    video->io_hooks[0] = D_01EA7398;
    video->io_hooks[1] = D_01EA73C0;
    video->io_hooks[3] = D_01EA7410;
    if (!video->preloaded && !(flags & 0x200000))
        while (video->io.idle(&video->io)) {
        }
    return video;

free_video:
    radfree(video);
out_of_memory:
    copy_error(D_01F21970);
close_io:
    if (!from_memory)
        initial.io.close(&initial.io);
    return 0;
}
