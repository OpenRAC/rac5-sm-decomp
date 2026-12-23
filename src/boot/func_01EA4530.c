/* RAC5 role
 * Symbol: func_01EA4530
 * Name: FeedSoundOutput
 * Kind: descriptive
 * Subsystem: Bink / Sound
 * Confidence: high
 * Behavior: Moves decoded sound from the ring buffer of every track to its
 *   output device. It does nothing without a device function or when the sound
 *   callback cannot be suspended. For each track it repeats while the device
 *   is ready and enough sound is buffered: it locks device memory, copies or
 *   converts to 8 bit samples, wraps at the end of the ring, advances the read
 *   position and unlocks the device with the number of bytes.
 * Evidence: BinkDoFrame, BinkNextFrame, BinkWait and func_01EA7450 use it.
 *   The three function pointers at the start of a track record are called with
 *   the arguments of a ready test, a lock and an unlock.
 *   RADCB_try_to_suspend_callback and RADCB_resume_callback protect the loop.
 *   The two limits before the last frame of the sound are inferred from their
 *   use.
 * Scope: SCUS_976.15, BOOT 0x01EA4530, one placement
 */

/* USA boot 0x01EA4530, 832 bytes. */
typedef struct BinkSound BinkSound;

struct BinkSound {
    int (*ready)(BinkSound *sound);
    int (*lock)(BinkSound *sound, unsigned char **buffer, unsigned int *bytes);
    void (*unlock)(BinkSound *sound, unsigned int bytes);
    unsigned char fields0c[0x20];
    unsigned char *start;
    unsigned char *end;
    unsigned char *write;
    unsigned char *read;
    void *decoder;
    unsigned int buffered;
    unsigned int eight_bits;
    int last_frame;
    unsigned char fields4c[8];
    unsigned int threshold;
    unsigned int block_mask;
    unsigned char fields5c[0x120];
};

typedef struct {
    unsigned char fields00[0x0c];
    int frame;
    unsigned char fields10[0x2d8];
    unsigned int track_count;
    unsigned char fields2ec[4];
    BinkSound *tracks;
    unsigned char fields2f4[0x4c];
    unsigned char sound_callback[0x40];
} Bink;

extern int D_01EFAF88;
extern int RADCB_try_to_suspend_callback(int handler, void *state);
extern void RADCB_resume_callback(int handler, void *state);
extern void radmemcpy(void *destination, const void *source, unsigned int bytes);

static __inline__ unsigned char *CopyAsBytes(unsigned char *out, const unsigned char *in, unsigned int bytes)
{
    const short *samples = (const short *)in;
    unsigned int count = bytes >> 1;

    while (count) {
        *out = (*samples >> 8) - 128;
        out++;
        samples++;
        count--;
    }
    return out;
}

void func_01EA4530(Bink *bink)
{
    unsigned int i;

    if (bink->tracks[bink->track_count - 1].ready == 0)
        return;
    if (!RADCB_try_to_suspend_callback(D_01EFAF88, bink->sound_callback))
        return;
    for (i = 0; i < bink->track_count; i++) {
        while (bink->tracks[i].ready(&bink->tracks[i])) {
            unsigned char *out;
            unsigned int bytes;
            unsigned int first;

            if (bink->tracks[i].buffered <= bink->tracks[i].threshold
                && (bink->frame <= bink->tracks[i].last_frame || bink->tracks[i].buffered == 0))
                break;
            if (!bink->tracks[i].lock(&bink->tracks[i], &out, &bytes))
                break;
            if (bink->tracks[i].eight_bits)
                bytes <<= 1;
            if (bytes > bink->tracks[i].buffered)
                bytes = bink->tracks[i].buffered;
            if (bink->frame <= bink->tracks[i].last_frame)
                bytes &= bink->tracks[i].block_mask << bink->tracks[i].eight_bits;
            bink->tracks[i].buffered -= bytes;
            first = bink->tracks[i].end - bink->tracks[i].read;
            if (first < bytes) {
                if (first) {
                    if (bink->tracks[i].eight_bits) {
                        out = CopyAsBytes(out, bink->tracks[i].read, first);
                    } else {
                        radmemcpy(out, bink->tracks[i].read, first);
                        out += first;
                    }
                }
                if (bink->tracks[i].eight_bits)
                    CopyAsBytes(out, bink->tracks[i].start, bytes - first);
                else
                    radmemcpy(out, bink->tracks[i].start, bytes - first);
                bink->tracks[i].read = bink->tracks[i].start + (bytes - first);
            } else {
                if (bink->tracks[i].eight_bits)
                    CopyAsBytes(out, bink->tracks[i].read, bytes);
                else
                    radmemcpy(out, bink->tracks[i].read, bytes);
                bink->tracks[i].read += bytes;
            }
            if (bink->tracks[i].eight_bits)
                bytes >>= 1;
            bink->tracks[i].unlock(&bink->tracks[i], bytes);
        }
    }
    RADCB_resume_callback(D_01EFAF88, bink->sound_callback);
}
