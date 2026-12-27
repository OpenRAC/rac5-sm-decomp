/* RAC5 role
 * Symbol: func_1770D0
 * Name: ShowProgressRatio
 * Kind: descriptive
 * Subsystem: HUD / Progress panel
 * Confidence: high
 * Behavior: Updates HUD slot zero with type two and the ratio of progress to total,
 *   capped at one. Ignores disabled records and keys for other entries.
 * Evidence: func_0AE430 takes the slot, type and amount. The event that supplies the
 *   matching ID is unknown.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x1784E0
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
extern struct Slot *func_0AE430(int index, unsigned char value, float amount);

void func_1770D0(Owner *o, Key *key)
{
    Rec *rec = o->rec;

    if ((rec->flags & 1) != 0 && rec->id == key->id) {
        float ratio = rec->progress / rec->total;

        if (1.0f < ratio) {
            ratio = 1.0f;
        }
        func_0AE430(0, 2, ratio);
    }
}
