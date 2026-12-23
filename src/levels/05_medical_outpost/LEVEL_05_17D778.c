/* RAC5 role
 * Symbol: func_17D778
 * Name: Lvl05Controller::update
 * Kind: descriptive
 * Subsystem: Level 5 / Script controller
 * Confidence: high
 * Behavior: Runs the script of level 5 once per frame. It starts the level
 *   loop sound, spawns three guards at their spots when the third wave is
 *   active, and when a watched actor dies follows it with the camera for two
 *   seconds before turning the view back to it. It hides or shows the two
 *   objects of a room depending on whether the camera is inside its volume,
 *   starts a music object and plays the movie when their trigger volumes are
 *   entered, runs a ten second timer between a start and a goal volume with
 *   its screen line, and clears a hint line when the camera leaves the room.
 * Evidence: The function is the update callback registered for the class
 *   Lvl05Controller. func_082088 tests a trigger volume against a point,
 *   D_00220E40 is the camera with its position at 0x30, D_002096F0 holds the
 *   current level, whose values 0x16 and 0x17 stand for the levels 3 and 6,
 *   and func_0256B8 is the movie request with func_17DF20 as completion. Field
 *   names of the settings are inferred from their use; the meaning of
 *   func_17C388 and func_0270A8 is unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x17D778; one complete USA placement
 */

/* LEVEL_05.REL:0x17D778 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Actor Actor;
typedef struct Volume Volume;
typedef struct Voice Voice;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float distance;
    float falloff;
} Sound;

typedef struct {
    char pad00[0x20];
    void (*start)(Actor *actor, int a, int mode, Vec4 *position, Vec4 *forward, Actor *sender, float scale);
} ActorClass;

typedef struct {
    int word_00;
    Volume *music_volume;
    int music_id;
    Volume *room_volume;
    Actor *room_doors[2];
    Volume *start_volume;
    Volume *goal_volume;
    Volume *movie_volume;
    Actor *guard_spots[3];
} Config;

typedef struct {
    float timer;
    int word_04;
    Actor *dead;
    unsigned char timer_state;
    Voice *voice;
} State;

typedef struct {
    char pad00[0x14];
    float delay;
    char pad18[5];
    unsigned char alert;
} GuardConfig;

struct Actor {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    ActorClass *type;
    char pad44;
    unsigned char state;
    char pad46[0x54 - 0x46];
    void *config;
    State *data;
    char pad5C[0x64 - 0x5C];
    int flags;
    char pad68[0x70 - 0x68];
    float timer;
    char pad74[0x80 - 0x74];
};

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x44 - 0x28];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

typedef struct {
    char pad00[0xC];
    Actor *actors;
    char pad10[0x30 - 0x10];
    unsigned int count;
} Group;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Camera;

typedef struct {
    char pad00000[0x10512];
    unsigned char wave;
    unsigned char wave_active;
} Progress;

extern Progress *D_001E332C;
extern unsigned int D_001E3338;
extern Registry *D_001F5E10;
extern float D_001F769C;
extern float D_001F76A0;
extern unsigned char D_001F76A4;
extern Sound *D_001F76A8;
extern Sound *D_001F76AC;
extern int D_001F76B4;
extern int D_002096F0;
extern char D_00210750[];
extern char D_00210760[];
extern Camera D_00220E40;
extern Group *D_003829D0;
extern unsigned char g_RENDEREFFECT_SWIRLY_Active;

extern float sqrtf(float x);
extern void SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(Sound *sound, const Vec3 *position, float volume, Voice **voice, unsigned int flags);
extern unsigned int func_0002D8(int index);
extern void func_001000(int port);
extern void func_0018A0(int port);
extern void func_002C50(int port);
extern void func_003170(float rate, const Vec4 *position, int snap);
extern void func_0036E8(float x, float y, int first, int second);
extern void func_003718(float x, float y, int first, int second);
extern void func_003BA0(int value);
extern void *func_0198F0(void);
extern int func_019A28(Volume *volume);
extern void func_0256B8(int a0, int a1, void (*done)(void), void (*skipped)(void), int a4, int a5, int a6);
extern unsigned char func_0263C0(unsigned int index);
extern unsigned int func_026268(int index, unsigned int bit);
extern int func_0270A8(void);
extern void func_02A888(int id, int enable);
extern void func_037E10(Vec3 *direction, Camera *camera);
extern void func_0399D8(int value);
extern Actor *func_079BE0(Entry *entry, unsigned int key, Actor *spot, int flags);
extern void func_07E070(Actor *actor, Sound *sound, int a2, int a3, int a4, int a5, int a6, int a7, float volume, float pitch, float distance, float falloff);
extern Actor *func_081FF0(int id);
extern int func_082088(const Volume *volume, const void *point);
extern int func_0B21F8(char *line, int index, unsigned int flags);
extern int func_0B2228(int index);
extern int func_17C388(Actor *actor);
extern void func_17DF20(void);

static __inline__ Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_001F5E10->count; i++) {
        if (D_001F5E10->entries[i].key == key)
            return &D_001F5E10->entries[i];
    }
    return 0;
}

static __inline__ Actor *Create(unsigned int class_key, unsigned int key, Actor *spot)
{
    Entry *entry = FindEntry(class_key);

    if (entry == 0)
        return 0;
    return func_079BE0(entry, key, spot, 0xFF);
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        float scale = 1.0f / sqrtf(square);

        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

static __inline__ Camera *GetCamera(void)
{
    return &D_00220E40;
}

static __inline__ void Hide(Actor *actor)
{
    actor->flags |= 0x20;
}

static __inline__ void Freeze(Actor *actor)
{
    actor->flags |= 0x10;
}

static __inline__ void Show(Actor *actor)
{
    actor->flags &= ~0x20;
}

static __inline__ void Unfreeze(Actor *actor)
{
    actor->flags &= ~0x10;
}

static __inline__ int CurrentLevel(void)
{
    int level = D_002096F0;

    if (level == 0x16)
        level = 3;
    else if (level == 0x17)
        level = 6;
    return level;
}

void func_17D778(Actor *actor)
{
    State *data = actor->data;
    Config *config = actor->config;
    int camera_mode = 0;

    if (data->voice == 0)
        SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(D_001F76AC, 0, 0.0f, &data->voice, D_001E3338);
    if (D_001E332C->wave_active && D_001E332C->wave >= 3 && config->guard_spots[0] != 0) {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            Actor *guard = Create(0x40E26853, 0x40E26853, config->guard_spots[i]);

            config->guard_spots[i] = 0;
            if (guard != 0) {
                GuardConfig *guard_config = guard->config;

                guard_config->alert = 1;
                guard_config->delay = 4.5f;
            }
        }
    }
    if (actor->state == 0) {
        Actor *other = D_003829D0->actors;
        Actor *end = other + D_003829D0->count;

        for (; other != end; other++) {
            if ((other->flags & 1) && func_17C388(other)) {
                data->dead = other;
                actor->state = 1;
                actor->timer = 0.0f;
                D_001F76B4++;
                break;
            }
        }
    } else if (actor->state == 1) {
        actor->timer += 1.0f / 30.0f;
        if (actor->timer >= 2.0f) {
            Vec3 direction;
            unsigned int port;

            actor->state = 0;
            Sub(&direction, (Vec3 *)&data->dead->position, (Vec3 *)&GetCamera()->position);
            Normalize(&direction);
            func_037E10(&direction, 0);
            for (port = 0; port < 2; port++)
                func_002C50(port);
            func_0018A0(0);
            func_001000(0);
        } else {
            camera_mode = 1;
        }
    }
    if (!(config->room_doors[0]->flags & 0x10) && !func_082088(config->room_volume, &GetCamera()->position)) {
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 31 of 475 words differ */
            Hide(config->room_doors[0]);
            Freeze(config->room_doors[0]);
            Hide(config->room_doors[1]);
            Freeze(config->room_doors[1]);
        } while (0);
    } else if ((config->room_doors[0]->flags & 0x10) && func_082088(config->room_volume, &GetCamera()->position)) {
        Show(config->room_doors[0]);
        Unfreeze(config->room_doors[0]);
        Show(config->room_doors[1]);
        Unfreeze(config->room_doors[1]);
    }
    if (config->music_volume != 0 && func_019A28(config->music_volume)) {
        Actor *speaker;

        if (D_001F76A8 != 0)
            func_07E070(actor, D_001F76A8, 0, 0, 0, 0, 0, 1, D_001F76A8->volume, D_001F76A8->pitch, D_001F76A8->distance, D_001F76A8->falloff);
        func_02A888(config->music_id, 0);
        speaker = func_081FF0(config->music_id);
        speaker->type->start(speaker, 0, 3, &actor->position, &actor->forward, actor, 1.0f);
        config->music_volume = 0;
    }
    if (camera_mode == 0) {
        func_0036E8(D_001F769C, 1.0f, 12, 0);
        func_003718(D_001F76A0, 1.0f, 12, 0);
    } else if (camera_mode == 1) {
        func_0399D8(1);
        func_003170(0.0f, &data->dead->position, 0);
        func_0036E8(7.0f, 1.0f, 12, 0);
        func_003BA0(0);
    }
    if (data->timer_state == 0) {
        data->timer -= 1.0f / 30.0f;
        if (func_082088(config->start_volume, func_0198F0()) && data->timer <= 0.0f) {
            data->timer = 0.0f;
            data->timer_state = 1;
        }
    } else if (data->timer_state == 1) {
        data->timer += 1.0f / 30.0f;
        if (data->timer >= 10.0f) {
            func_0B2228(-40);
            data->timer = 10.0f;
            data->timer_state = 0;
            return;
        }
        func_0B21F8(D_00210750, -40, 0xFFFFFFFF);
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
            if (func_082088(config->goal_volume, func_0198F0()))
                data->timer_state = 3;
        } while (0);
    }
    if (!func_026268(CurrentLevel() * 2 + 2, 1) && config->movie_volume != 0 && func_082088(config->movie_volume, &GetCamera()->position)) {
        g_RENDEREFFECT_SWIRLY_Active = 0;
        func_0256B8(1, 1, func_17DF20, 0, 0, -1, 1);
        config->movie_volume = 0;
    }
    if (D_001F76A4 && !func_0263C0(6) && !func_0270A8() && !func_082088(config->room_volume, &GetCamera()->position)) {
        if (func_0002D8(2) != 4) {
            func_0B2228(-55);
            func_0B21F8(D_00210760, -55, 0xFFFFFFFF);
        }
        D_001F76A4 = 0;
    }
}
