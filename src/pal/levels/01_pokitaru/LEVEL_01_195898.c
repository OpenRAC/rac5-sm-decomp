/* RAC5 role
 * Symbol: func_195898
 * Name: ShowProgressRatio
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: high
 * Behavior: Updates HUD slot zero with type two and the ratio of progress to total,
 *   capped at one. Ignores disabled records and keys for other entries.
 * Evidence: func_0B4BB8 takes the slot, type and amount. The event that supplies the
 *   matching ID is unknown.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x196D38
 */
typedef struct {
    int id;
    char pad_04[8];
    float progress;
    char pad_10[0x1C];
    float total;
    char pad_30[0x15C];
    unsigned int flags;
} Rec;

typedef struct {
    char pad_00[0x58];
    Rec *rec;
} Owner;

typedef struct {
    int id;
} Key;

struct Slot;
extern struct Slot *func_0B4BB8(int index, unsigned char value, float amount);

void func_195898(Owner *o, Key *key)
{
    Rec *rec = o->rec;

    if ((rec->flags & 1) != 0 && rec->id == key->id) {
        float ratio = rec->progress / rec->total;

        if (1.0f < ratio) {
            ratio = 1.0f;
        }
        func_0B4BB8(0, 2, ratio);
    }
}
