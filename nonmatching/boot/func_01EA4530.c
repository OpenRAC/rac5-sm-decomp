/* USA boot at 0x01EA4530. Isolated pinned/pinned link emitted 828 bytes for a 832-byte
 * retail body. 180 word positions differ, starting at +0x40.
 * Review the RADCB argument types and callback table users, then recover the track pointer
 * reload across the ready/lock/unlock loop.
 */

/* Drain the Bink audio track rings through their device callbacks. */

typedef struct AudioTrack AudioTrack;
struct AudioTrack {
    int (*ready)(AudioTrack *);
    int (*lock)(AudioTrack *, unsigned char **, unsigned int *);
    void (*unlock)(AudioTrack *, unsigned int);
    unsigned char reserved_0c[0x20];
    unsigned char *ring_begin;
    unsigned char *ring_end;
    unsigned char reserved_34[4];
    unsigned char *read_cursor;
    unsigned char reserved_3c[4];
    unsigned int pending_bytes;
    unsigned int convert_to_u8;
    int frame_limit;
    unsigned char reserved_4c[8];
    unsigned int threshold;
    unsigned int size_mask;
    unsigned char reserved_5c[0x120];
};

typedef struct {
    unsigned char reserved_00[12];
    int frame;
    unsigned char reserved_10[0x2d8];
    unsigned int track_count;
    unsigned char reserved_2ec[4];
    AudioTrack *tracks;
    unsigned char reserved_2f4[0x4c];
    unsigned char callback_state[1];
} AudioOwner;

extern void *D_01EFAF88;
extern int RADCB_try_to_suspend_callback(void *, void *);
extern void RADCB_resume_callback(void *, void *);
extern void radmemcpy(void *, const void *, unsigned int);

static __inline__ unsigned char *convert_samples(unsigned char *out,
                                                  const unsigned char *source,
                                                  unsigned int bytes)
{
    const unsigned short *samples = (const unsigned short *)source;
    unsigned int i;
    for (i = bytes >> 1; i != 0; i--)
        *out++ = (*samples++ >> 8) - 128;
    return out;
}

void func_01EA4530(AudioOwner *audio)
{
    unsigned int i;

    if (audio->tracks[(int)audio->track_count - 1].ready == 0)
        return;
    if (!RADCB_try_to_suspend_callback(D_01EFAF88, audio->callback_state))
        return;

    for (i = 0; i < audio->track_count; i++) {
        for (;;) {
            AudioTrack *track = &audio->tracks[i];
            unsigned char *out;
            unsigned char *read;
            unsigned int bytes;
            unsigned int first;

            if (!track->ready(track))
                break;
            track = &audio->tracks[i];
            if (track->pending_bytes <= track->threshold &&
                (track->frame_limit >= audio->frame || track->pending_bytes == 0))
                break;
            if (!track->lock(track, &out, &bytes))
                break;

            track = &audio->tracks[i];
            if (track->convert_to_u8)
                bytes <<= 1;
            if (bytes > track->pending_bytes)
                bytes = track->pending_bytes;
            if (track->frame_limit >= audio->frame)
                bytes &= track->size_mask << (track->convert_to_u8 & 31);

            read = track->read_cursor;
            track->pending_bytes -= bytes;
            first = track->ring_end - read;
            if (first < bytes) {
                if (first != 0) {
                    if (track->convert_to_u8)
                        out = convert_samples(out, read, first);
                    else {
                        radmemcpy(out, read, first);
                        out += first;
                    }
                }

                track = &audio->tracks[i];
                if (track->convert_to_u8)
                    convert_samples(out, track->ring_begin, bytes - first);
                else
                    radmemcpy(out, track->ring_begin, bytes - first);
                track = &audio->tracks[i];
                track->read_cursor = track->ring_begin + bytes - first;
            } else {
                if (track->convert_to_u8)
                    convert_samples(out, read, bytes);
                else
                    radmemcpy(out, read, bytes);
                track = &audio->tracks[i];
                track->read_cursor += bytes;
            }
            track = &audio->tracks[i];
            if (track->convert_to_u8)
                bytes >>= 1;
            track->unlock(track, bytes);
        }
    }

    RADCB_resume_callback(D_01EFAF88, audio->callback_state);
}
