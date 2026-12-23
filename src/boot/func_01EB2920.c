/* RAC5 role
 * Symbol: func_01EB2920
 * Name: OpenSound
 * Kind: descriptive
 * Subsystem: RAD sound / Track callbacks
 * Confidence: high
 * Behavior: Opens a sound track for a movie. Clears the track record, stores
 *   the rate, the channel count and the default volume and pan, installs the
 *   eight track callbacks, prepares mixing to 48000 Hz stereo and links the
 *   track into the list of open tracks. For the first track it registers and
 *   starts the mixer callback. Returns 1, or 0 when the callback cannot be
 *   registered or started.
 * Evidence: BinkOpenRAD_IOP returns this address as the sound opener of the
 *   driver. init_mix_info receives the output rate 48000 and two channels, and
 *   func_01EB2600 is the mixer handed to RAD_IOPRegisterSoundCallback. The bit
 *   depth and the flags arguments are not read.
 * Scope: SCUS_976.15, BOOT 0x01EB2920, one placement
 */

/* USA boot 0x01EB2920, 376 bytes. */
typedef struct Bink Bink;

typedef struct {
    unsigned int initial_step;
    unsigned int whole_step;
    unsigned int fraction_even;
    unsigned int fraction;
    unsigned int volume[2];
    unsigned int flags;
} MixInfo;

typedef struct BinkSound BinkSound;

struct BinkSound {
    int (*ready)(BinkSound *sound);
    int (*lock)(BinkSound *sound, unsigned char **buffer, unsigned int *size);
    int (*unlock)(BinkSound *sound, unsigned int filled);
    void (*set_volume)(BinkSound *sound, int volume);
    void (*set_pan)(BinkSound *sound, int pan);
    int (*set_paused)(BinkSound *sound, int pause);
    int (*set_on_off)(BinkSound *sound, int on);
    void (*close)(BinkSound *sound);
    unsigned char fields20[0x3C];
    unsigned int starved;
    int threaded;
    int playing;
    unsigned int latency;
    unsigned char fields6C[4];
    unsigned int rate;
    unsigned int bits;
    unsigned int channels;
    int volume;
    int pan;
    unsigned char fields84[4];
    int paused;
    MixInfo mix;
    BinkSound *previous;
    BinkSound *next;
    unsigned char fieldsB0[0xCC];
};

typedef struct MixRequest MixRequest;

typedef struct SoundCallback {
    int fields00[4];
    unsigned int channel;
    int (*callback)(MixRequest *request);
    struct SoundCallback *previous;
    struct SoundCallback *next;
    unsigned int handle;
} SoundCallback;

extern BinkSound *D_01EFC1D0;               /* list of the open sounds */
extern SoundCallback D_01FD4140;
extern int rac5_bink_open_handle;
extern void radmemset(void *target, int value, unsigned int bytes);
extern void init_mix_info(MixInfo *mix, unsigned int output_rate, unsigned int input_rate,
                          unsigned int output_channels, unsigned int input_channels, unsigned int input_bits);
extern int RAD_IOPRegisterSoundCallback(SoundCallback *callback);
extern int RAD_IOPStartSound(SoundCallback *callback);
extern int RAD_IOPUnregisterSoundCallback(SoundCallback *callback);
extern int func_01EB2600(MixRequest *request);
extern int func_01EB2A98(BinkSound *sound);
extern int func_01EB2AA0(BinkSound *sound, unsigned char **buffer, unsigned int *size);
extern int func_01EB2AA8(BinkSound *sound, unsigned int filled);
extern void func_01EB2AB0(BinkSound *sound, int volume);
extern void func_01EB2AE8(BinkSound *sound, int pan);
extern int func_01EB2B28(BinkSound *sound, int on);
extern int func_01EB2B38(BinkSound *sound, int pause);
extern void func_01EB2B48(BinkSound *sound);

int func_01EB2920(BinkSound *sound, unsigned int rate, unsigned int bits, unsigned int channels,
                  unsigned int flags, Bink *bink)
{
    radmemset(sound, 0, sizeof(*sound));
    sound->bits = 16;
    sound->starved = 0;
    sound->rate = rate;
    sound->channels = channels;
    sound->paused = 0;
    sound->latency = 0;
    sound->threaded = 1;
    sound->playing = 1;
    sound->volume = 0x8000;
    sound->pan = 0x8000;
    sound->ready = func_01EB2A98;
    sound->lock = func_01EB2AA0;
    sound->unlock = func_01EB2AA8;
    sound->set_volume = func_01EB2AB0;
    sound->set_pan = func_01EB2AE8;
    sound->set_paused = func_01EB2B38;
    sound->set_on_off = func_01EB2B28;
    sound->close = func_01EB2B48;
    init_mix_info(&sound->mix, 48000, rate, 2, channels, 16);
    sound->previous = 0;
    sound->next = D_01EFC1D0;
    if (sound->next == 0) {
        D_01FD4140.channel = rac5_bink_open_handle;
        D_01FD4140.callback = func_01EB2600;
        if (!RAD_IOPRegisterSoundCallback(&D_01FD4140))
            return 0;
        if (!RAD_IOPStartSound(&D_01FD4140)) {
            RAD_IOPUnregisterSoundCallback(&D_01FD4140);
            return 0;
        }
    } else {
        sound->next->previous = sound;
    }
    D_01EFC1D0 = sound;
    return 1;
}
