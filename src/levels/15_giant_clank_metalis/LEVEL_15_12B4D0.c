/* RAC5 role
 * Symbol: func_12B4D0
 * Name: UpdateSoundEmitters
 * Kind: descriptive
 * Subsystem: Sound / Emitters
 * Confidence: high
 * Behavior: Ages every active sound emitter by one frame and removes an
 *   emitter whose time exceeds its duration by copying the last one over it.
 *   When an emitter is due it interpolates the volume over its life, picks one
 *   sound of its set at random, and starts it through func_12B2C0 if the
 *   listener is within the range of that sound group. It then adds a random
 *   delay to the time of the next sound.
 * Evidence: func_12B2C0 is an accepted source that starts a positional sound
 *   from the same group table and D_0015D5C8 sound entry, and D_00177D78 is
 *   the matrix record that the level sound update receives as listener.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x12B4D0, LEVEL_21.REL + 0x12B4D0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x12B4D0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float unk_00;
    float duration;
    float min_delay;
    float max_delay;
    float min_pitch;
    float max_pitch;
    int *sounds;
    int sound_count;
    float start_volume;
    float end_volume;
    float inner_range;
    float outer_range;
} EmitterType;

typedef struct {
    EmitterType *type;
    Vec3 pos;
    float time;
    float next_time;
} Emitter;

typedef struct {
    void *next;
    void *prev;
} Link;

typedef struct {
    void *sound;
    Link voices;
    int voice_count;
    float range_squared;
} SoundGroup;

typedef struct {
    void *voice;
    Link link;
} VoiceNode;

typedef struct {
    SoundGroup groups[48];
    VoiceNode nodes[64];
    VoiceNode *free_nodes;
    Emitter emitters[64];
    int emitter_count;
} SoundState;

typedef struct {
    char pad_00[0x08];
    float pitch;
    char pad_0C[0x1C];
    float volume;
} SoundInfo;

typedef struct {
    float axes[12];
    Vec3 pos;
} Listener;

extern SoundState D_002F2FE0;
extern SoundInfo D_0015D5C8[];
extern Listener D_00177D78;

extern int rand(void);
extern void *func_12B2C0(int sound, SoundGroup *group, Vec3 *pos, void **out, float inner_range, float outer_range,
                         float volume, float pitch);

static __inline__ float RandRange(float low, float high)
{
    float span = high - low;

    return low + span * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ float Lerp(float a, float b, float time)
{
    return (b - a) * time + a;
}

static __inline__ float DistanceSquared(Vec3 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ int PickSound(EmitterType *type)
{
    if (type->sound_count < 2) {
        return type->sounds[0];
    }
    return type->sounds[(unsigned int)rand() % (unsigned int)type->sound_count];
}

void func_12B4D0(void)
{
    Emitter *emitter;
    Emitter *end;
    EmitterType *type;
    float time;

    emitter = D_002F2FE0.emitters;
    end = emitter + D_002F2FE0.emitter_count;
    while (emitter != end) {
        type = emitter->type;
        time = emitter->time + 1.0f;
        if (time > type->duration) {
            end--;
            *emitter = *end;
        } else {
            emitter->time = time;
            if (time >= emitter->next_time) {
                float volume = Lerp(type->start_volume, type->end_volume, time / type->duration);
                int sound = PickSound(type);
                Listener *listener = &D_00177D78;
                SoundGroup *group = &D_002F2FE0.groups[sound];

                if (DistanceSquared(&listener->pos, &emitter->pos) < group->range_squared) {
                    SoundInfo *info = &D_0015D5C8[sound];
                    float pitch = RandRange(type->min_pitch, type->max_pitch);

                    func_12B2C0(sound, group, &emitter->pos, 0, type->inner_range, type->outer_range,
                                info->volume * volume, info->pitch * pitch);
                }
                emitter->next_time += RandRange(type->min_delay, type->max_delay);
            }
            emitter++;
        }
    }
    D_002F2FE0.emitter_count = end - D_002F2FE0.emitters;
}
