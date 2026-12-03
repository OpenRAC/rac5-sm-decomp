typedef struct ATRACInstance {
    unsigned char pad[0x70];
    int playing;
    unsigned char before_paused[4];
    unsigned char paused;
    unsigned char tail[3];
} ATRACInstance;

/* Lower the boolean result to a byte-sized aggregate. */
typedef struct {
    unsigned char value;
} bool8;

extern int SND_IsATRACPlaying__FP13ATRACInstance(ATRACInstance *instance);

int SND_IsATRACPaused__FP13ATRACInstance(ATRACInstance *instance)
{
    bool8 paused;

    paused.value = 0;
    if (SND_IsATRACPlaying__FP13ATRACInstance(instance)) {
        paused.value = instance->paused != 0;
    }
    return paused.value;
}
