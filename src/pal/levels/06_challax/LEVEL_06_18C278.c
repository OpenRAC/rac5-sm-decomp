/* RAC5 role
 * Symbol: func_18C278
 * Name: ShowProgressRatio
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: high
 * Behavior: Updates HUD slot zero with type two and the ratio of progress to total,
 *   capped at one. Ignores disabled records and keys for other entries.
 * Evidence: func_0AF3F8 takes the slot, type and amount. The event that supplies the
 *   matching ID is unknown.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x18D768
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
extern struct Slot *func_0AF3F8(int index, unsigned char value, float amount);

void func_18C278(Owner *o, Key *key)
{
    Rec *rec = o->rec;

    if ((rec->flags & 1) != 0 && rec->id == key->id) {
        float ratio = rec->progress / rec->total;

        if (1.0f < ratio) {
            ratio = 1.0f;
        }
        func_0AF3F8(0, 2, ratio);
    }
}
