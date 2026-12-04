/* USA boot BinkClose (448 body bytes).
 * Isolated gnu-ee-trial link gives 456 bytes and 108 differing words.
 * The first differing word starts at byte 20.
 * Resolve the shared five-argument callback-unregister ABI and recheck the per-track cleanup loop.
 */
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
    int io_handler = 0;
    int sound_handler = 0;
    unsigned int i;

    if (!bink)
        return;

    BinkPause(bink, 1);
    if (!(bink->flags & 0x08000000) && !bink->file_buffer)
        io_handler = D_01EFAF84;
    if (bink->sound_count)
        sound_handler = D_01EFAF88;
    switch (RADCB_unregister_2_callbacks(io_handler, bink->io_callback,
                                         sound_handler, bink->sound_callback, 1)) {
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
