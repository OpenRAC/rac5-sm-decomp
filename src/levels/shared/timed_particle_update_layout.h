typedef struct Root Root;

typedef struct {
    unsigned char reserved[4];
    float interval;
    unsigned char reserved_08[0x14 - 0x08];
    unsigned char emit_extra;
} Settings;

typedef struct {
    unsigned char reserved[0x14];
    void *holder;
} Emitter;

struct Root {
    Root *prev;
    Root *next;
    unsigned char reserved_08[0x14 - 0x08];
    Settings *settings;
    unsigned char reserved_18[0x40 - 0x18];
    float elapsed;
    unsigned char reserved_44[4];
    Emitter extra_emitter;
};

extern void func_077EA8(Root *root);
extern void func_077F58(Emitter *emitter);
extern void func_075AC0(Root *particle, Root *root);
