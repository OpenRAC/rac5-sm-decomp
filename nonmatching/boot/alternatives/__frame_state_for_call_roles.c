/* USA boot DWARF2 frame-state lookup. The layout follows the EE callers and
 * the offsets used by the boot's CIE and CFA decoders. */
struct BootFrameState {
    void *cfa;
    void *exception_table;
    long cfa_offset;
    long argument_size;
    long register_value[80];
    unsigned short cfa_register;
    unsigned short return_column;
    unsigned char saved_register[80];
};

struct BootFrameWalk {
    struct BootFrameState frame;
    struct BootFrameWalk *saved;
};

struct BootFrameEntry {
    unsigned int length;
    unsigned int cie_distance;
    void *first_pc;
    unsigned int pc_range;
};

struct BootCieInfo {
    const char *augmentation;
    void *exception_table;
    unsigned int code_alignment;
    int data_alignment;
    unsigned int return_column;
};

typedef char BootFrameState_size[sizeof(struct BootFrameState) == 0x2F0 ? 1 : -1];
typedef char BootFrameWalk_size[sizeof(struct BootFrameWalk) == 0x2F8 ? 1 : -1];
typedef char BootFrameEntry_size[sizeof(struct BootFrameEntry) == 0x10 ? 1 : -1];

extern const struct BootFrameEntry *func_01E98D60(void *pc);
extern const unsigned char *func_01E98E48(const struct BootFrameEntry *entry,
                                          struct BootCieInfo *info);
extern const unsigned char *func_01E98F50(const unsigned char *cursor,
                                          struct BootFrameWalk *walk,
                                          struct BootCieInfo *info, void **pc);
extern const unsigned char *func_01E98750(const unsigned char *cursor,
                                          unsigned int *value);
extern void *memset(void *address, int value, unsigned int bytes);
extern void *memcpy(void *destination, const void *source, unsigned int bytes);

struct BootFrameState *__frame_state_for(void *target, struct BootFrameState *output)
{
    const struct BootFrameEntry *entry;
    const unsigned char *cursor;
    const unsigned char *limit;
    const struct BootFrameEntry *cie;
    struct BootCieInfo info;
    struct BootFrameWalk walk;
    void *location;

    entry = func_01E98D60(target);
    if (entry == 0)
        return 0;

    cursor = func_01E98E48(entry, &info);
    if (cursor == 0)
        return 0;

    memset(&walk, 0, sizeof(walk));
    walk.frame.return_column = info.return_column;
    walk.frame.exception_table = info.exception_table;

    cie = (const struct BootFrameEntry *)
        ((const unsigned char *)&entry->cie_distance - entry->cie_distance);
    limit = (const unsigned char *)cie + cie->length + sizeof(cie->length);
    while (cursor < limit)
        cursor = func_01E98F50(cursor, &walk, &info, 0);

    cursor = (const unsigned char *)(entry + 1);
    if (*info.augmentation == 'z') {
        unsigned int skip;
        cursor = func_01E98750(cursor, &skip);
        cursor += skip;
    }

    limit = (const unsigned char *)entry + entry->length + sizeof(entry->length);
    location = entry->first_pc;
    while (cursor < limit && location <= target)
        cursor = func_01E98F50(cursor, &walk, &info, &location);

    memcpy(output, &walk.frame, sizeof(walk.frame));
    return output;
}
