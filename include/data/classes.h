/* Registry keys select descriptors. The loader checks the field text and revision.
   Hook slots are addresses. Their signatures can differ between classes. */

typedef struct {
    f32 values[11];
    u8 unk_2C[4];
} ClassValues;

typedef struct {
    char *name;
    void *activate;
    void *deactivate;
    void *update;
    void *hit;
    char *fields;
    u32 revision;
    u32 unk_1C;
    void *hooks[4];
    void *level_setup;
    ClassValues *first_table;
    ClassValues *second_table;
    u32 unk_3C;
    u32 unk_40;
    void *extra_hooks[9];
} ObjectClass;

typedef struct {
    u32 key;
    ObjectClass *descriptor;
} ClassEntry;
