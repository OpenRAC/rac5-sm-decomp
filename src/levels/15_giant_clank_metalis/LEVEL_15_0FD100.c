/* Initializes the ring entry from a preset and clears its two state words. */
typedef struct {
    char *preset;
    char state[0x40];
    int word44;
    int word48;
} Entry;

extern void func_0E7A30(char *state, char *preset, int mode);

void func_0FD100(char *handle, char *preset)
{
    Entry *entry = (Entry *)handle;

    entry->preset = preset;
    func_0E7A30(entry->state, preset, 4);
    entry->word44 = 0;
    entry->word48 = 0;
}
