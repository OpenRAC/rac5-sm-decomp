/* RAC5 role
 * Symbol: BinkClose
 * Name: BinkClose
 * Kind: recovered
 * Subsystem: Bink / Playback
 * Confidence: high
 * Behavior: Pauses the movie, unregisters its read and sound callbacks and
 *   clears the global handler of each kind that is no longer used. Closes and
 *   frees every sound track, releases the shared color conversion buffers,
 *   frees the file buffer or closes the file reader, then clears the 0x388
 *   byte record and frees it. Does nothing for a null movie.
 * Evidence: The boot symbol table names this address. BinkPause,
 *   RADCB_unregister_2_callbacks, BinkAudioDecompressClose,
 *   FreeYUVGlobalMemory and radfree are the callees. BinkWait suspends the
 *   read callback through the same handler word D_01EFAF84.
 * Scope: SCUS_976.15, BOOT 0x01EA6AA8, one placement
 */

/* USA boot 0x01EA6AA8, 448 bytes. */
struct BinkSoundTrack {
    unsigned char fields00[0x1c];
    void (*close)(struct BinkSoundTrack *);
    unsigned char fields20[0x0c];
    void *allocation;
    unsigned char fields30[0x0c];
    void *decoder;
    unsigned char fields40[0x13c];
};

struct BinkIo {
    unsigned char fields00[0x14];
    void (*close)(struct BinkIo *);
    unsigned char fields18[0xec];
};

struct Bink {
    unsigned char fields00[0x20];
    unsigned int flags;
    unsigned char fields24[0xc4];
    void *file_buffer;
    unsigned int field_ec;
    struct BinkIo io;
    unsigned char io_callback[0x40];
    void *io_allocation;
    unsigned char fields238[0xb0];
    unsigned int sound_count;
    unsigned int field2ec;
    struct BinkSoundTrack *tracks;
    unsigned char fields2f4[0x4c];
    unsigned char sound_callback[0x44];
    void *allocation;
};

extern int D_01EFAF84;
extern int D_01EFAF88;
extern void BinkAudioDecompressClose(void *);
extern int BinkPause(struct Bink *, int);
extern int RADCB_unregister_2_callbacks(int, void *, int, void *, int);
extern void FreeYUVGlobalMemory(void);
extern void radfree(void *);
extern void radmemset(void *, int, unsigned int);

void BinkClose(struct Bink *bink)
{
    unsigned int i;
    int io_handler;
    int sound_handler;

    if (!bink)
        return;

    BinkPause(bink, 1);
    io_handler = (!(bink->flags & 0x08000000) && !bink->file_buffer) ? D_01EFAF84 : 0;
    sound_handler = bink->sound_count ? D_01EFAF88 : 0;
    switch (RADCB_unregister_2_callbacks(io_handler, bink->io_callback, sound_handler, bink->sound_callback, 1)) {
    case 1:
        D_01EFAF84 = 0;
        break;
    case 2:
        D_01EFAF88 = 0;
        break;
    case 3:
        D_01EFAF84 = 0;
        D_01EFAF88 = 0;
        break;
    }

    for (i = 0; i < bink->sound_count; ++i) {
        bink->tracks[i].close(&bink->tracks[i]);
        BinkAudioDecompressClose(bink->tracks[i].decoder);
        if (bink->tracks[i].allocation)
            radfree(bink->tracks[i].allocation);
    }
    FreeYUVGlobalMemory();
    if (bink->file_buffer) {
        if (!(bink->flags & 0x04000000))
            radfree(bink->file_buffer);
    } else {
        bink->io.close(&bink->io);
        radfree(bink->io_allocation);
    }
    if (bink->allocation)
        radfree(bink->allocation);
    radmemset(bink, 0, sizeof(*bink));
    radfree(bink);
}
