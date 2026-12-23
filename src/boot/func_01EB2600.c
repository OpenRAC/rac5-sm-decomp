/* RAC5 role
 * Symbol: func_01EB2600
 * Name: MixPlayingSounds
 * Kind: descriptive
 * Subsystem: RAD sound / Mixing
 * Confidence: high
 * Behavior: Fills the output buffer of a request in blocks of 1,024 bytes.
 *   For every block it clears a buffer of 512 integers, lets simp_mix add the
 *   data of each sound in the list D_01EFC1D0 that plays and is not paused,
 *   moves the read position of the sound and marks a sound that ran out of
 *   data, then converts the block to 16-bit samples, either replacing or
 *   mixing the previous contents. Returns 1, or 0 when there is no sound.
 * Evidence: The body calls simp_mix, copytoflat256format and
 *   mixtoflat256format by name and protects the fill count with DIntr and
 *   EIntr. The field names of the sound record follow their use here.
 * Scope: SCUS_976.15, BOOT 0x01EB2600, one placement
 */

/* USA boot 0x01EB2600, 456 bytes. */
typedef struct {
    int initial_step;
    int whole_step;
    int position;
    int fraction;
    int volume[2];
    unsigned int flags;
    unsigned int field1C;
} MixInfo;

typedef struct SoundRecord SoundRecord;
struct SoundRecord {
    unsigned char field00[44];
    unsigned char *start;
    unsigned char *end;
    unsigned char field34[4];
    unsigned char *read;
    unsigned char field3C[4];
    unsigned int filled;
    unsigned char field44[24];
    unsigned int starved;
    unsigned int field60;
    unsigned int playing;
    unsigned char field68[32];
    unsigned int paused;
    MixInfo mix;
    SoundRecord *next;
};

typedef struct {
    int copy;
    unsigned char *output;
    unsigned int size;
} MixRequest;

extern SoundRecord *D_01EFC1D0;
extern void radmemset(void *destination, int value, unsigned int count);
extern int DIntr(void);
extern int EIntr(void);
extern void simp_mix(MixInfo *mix, int **output, unsigned char **input, int output_size, int input_size);
extern void copytoflat256format(short *dst, int *src);
extern void mixtoflat256format(short *dst, int *src);

int func_01EB2600(MixRequest *request)
{
    int mixed[512];
    int *to;
    int *end;
    unsigned char *from;
    unsigned char *output;
    SoundRecord *sound;
    unsigned int block;
    unsigned int size;
    int used;
    int enabled;

    if (D_01EFC1D0 == 0)
        return 0;
    output = request->output;
    for (block = 0; block < request->size / 1024; block++) {
        radmemset(mixed, 0, sizeof(mixed));
        for (sound = D_01EFC1D0; sound; sound = sound->next) {
            if (sound->paused == 0 && sound->playing) {
                to = mixed;
                end = to + 512;
                while (to < end) {
                    if (sound->filled == 0) {
                        sound->starved = 1;
                        break;
                    }
                    from = sound->read;
                    if (from == sound->end)
                        from = sound->read = sound->start;
                    size = sound->end - from;
                    if (size > sound->filled)
                        size = sound->filled;
                    simp_mix(&sound->mix, &to, &from, (char *)end - (char *)to, size);
                    used = sound->read - from;
                    enabled = DIntr();
                    sound->filled += used;
                    if (enabled)
                        EIntr();
                    sound->read = from;
                }
            }
        }
        (request->copy ? copytoflat256format : mixtoflat256format)((short *)output, mixed);
        output += 1024;
    }
    return 1;
}
