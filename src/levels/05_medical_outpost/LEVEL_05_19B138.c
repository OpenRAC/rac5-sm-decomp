/* Test whether the current point is inside the volume from the actor configuration. */

typedef struct TriggerVolume TriggerVolume;

typedef struct {
    TriggerVolume *volume;
} TriggerConfig;

typedef struct {
    char pad00[0x54];
    TriggerConfig *config;
} Trigger;

extern void *func_0198F0(void);
extern int func_082088(const struct TriggerVolume *volume, const float *point);

int func_19B138(Trigger *trigger)
{
    TriggerConfig *config = trigger->config;
    const float *point = func_0198F0();

    return func_082088((const struct TriggerVolume *)config->volume, point) != 0;
}
