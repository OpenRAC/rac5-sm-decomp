/*
 * Particle update callback. The pinned link matches in LEVEL_01.
 * The other placements differ first at +0x44 and need three reviewed local call bindings.
 */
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

void func_0768A0(Root *root)
{
    Settings *settings = root->settings;
    Root *particle;

    root->elapsed += 0.033333333333333333f;
    if (root->elapsed >= settings->interval) {
        root->elapsed = 0.0f;
        func_077EA8(root);
        if (settings->emit_extra)
            func_077F58(&root->extra_emitter);
    }

    particle = root->next;
    if (particle != root) {
        do {
            func_075AC0(particle, root);
            particle = particle->next;
        } while (particle != root);
    }
}
