/* RAC5 role
 * Symbol: func_0F6120
 * Name: AttachChannelHandlers
 * Kind: inferred
 * Subsystem: Giant Clank / Handlers
 * Confidence: medium
 * Behavior: Attaches a handler to each channel of a group: a special handler
 *   for five reserved numbers, otherwise the launch handler of the numbered
 *   preset.
 * Evidence: Its case table has 5 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F6120, LEVEL_21.REL + 0x0F6120; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F6120 */
struct Handler {
    struct Handler *next;
};

struct Channel {
    char pad00[0xC];
    float *number;
};

struct Group {
    char pad00[4];
    struct Channel *channels;
    char pad08[0xC];
    unsigned short count;
};

struct Track {
    char pad00[0x34];
    struct Handler *handlers;
};

struct Slot {
    int sound;
    char pad04[8];
};

struct Game {
    char pad00000[0x4103C];
    struct Slot slots[1024];
    char pad4403C[0x134];
    int cameraTrack;
};

struct Preset {
    char pad00[0x9C];
};

extern struct Game D_002A8B58;
extern struct Preset D_002C2B90[];
extern float floorf(float x);
extern struct Handler *func_0F5F68(void);
extern struct Handler *func_0F5FD0(void);
extern struct Handler *func_0F6040(void);
extern struct Handler *func_0F60D8(void);
extern struct Handler *func_0F5EF8(struct Preset *preset);

static inline int AtMost(int value, int limit)
{
    return value >= limit ? limit : value;
}

static inline int AtLeast(int value, int limit)
{
    return value >= limit ? value : limit;
}

static inline void Attach(struct Track *track, struct Handler *handler)
{
    handler->next = track->handlers;
    track->handlers = handler;
}

void func_0F6120(struct Track **tracks, struct Group *group)
{
    int count = group->count;
    struct Track *first = *tracks;
    struct Channel *channels = group->channels;
    int number;
    int i;

    for (i = 0; i < count; i++) {
        struct Channel *channel = &channels[i];
        struct Track *track = &first[i];

        if (channel->number != 0) {
            switch ((int)floorf(*channel->number + 0.5f)) {
            case -1000:
                Attach(track, func_0F5F68());
                break;
            case -999:
                Attach(track, func_0F5FD0());
                break;
            case -998:
                Attach(track, func_0F6040());
                break;
            case -997:
                D_002A8B58.cameraTrack = i;
                break;
            case -996:
                Attach(track, func_0F60D8());
                break;
            default:
                number = AtLeast(AtMost((int)*channel->number, 1023), 0);
                if (number != 0 && D_002A8B58.slots[number].sound != -1) {
                    Attach(track, func_0F5EF8(&D_002C2B90[number]));
                }
                break;
            }
        }
    }
}
