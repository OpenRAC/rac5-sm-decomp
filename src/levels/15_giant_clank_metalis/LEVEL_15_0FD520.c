/* Initializes a ring entry and applies the preset's optional range. */
typedef struct {
    char pad00[0x20];
    unsigned char has_range;
    char pad21[3];
    float range_start;
    float range_end;
} Preset;

typedef struct {
    Preset *preset;
    char state[0x20];
    float limit;
} Entry;

extern void func_0E7A30(char *state, char *preset, int mode);
extern void func_0FD428(Entry *entry, Preset *preset, float start, float end);

void func_0FD520(Entry *entry, Preset *preset)
{
    entry->preset = preset;
    func_0E7A30(entry->state, (char *)preset, 2);
    if (preset->has_range != 0)
        func_0FD428(entry, preset, preset->range_start, preset->range_end);
    else
        entry->limit = 1.0e30f;
}
