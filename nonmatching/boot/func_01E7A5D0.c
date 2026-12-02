typedef struct {
    unsigned short field00;
    unsigned short texture;
    unsigned int field04;
    unsigned short slots;
    unsigned char flags;
    unsigned char field0b;
    unsigned int track_index;
} ParticleConfig;

typedef struct ParticleNode {
    struct ParticleNode *link0, *link1, *link2, *link3;
} ParticleNode;

typedef struct {
    ParticleConfig config;
    ParticleNode head;
    short index;
    unsigned char field22, page;
    unsigned short width, height;
} ParticleSystem;

typedef struct {
    unsigned char pool_state[0x3c];
    ParticleSystem systems[32];
    int count;
    unsigned char field540[0x40];
    short tracked[32];
    int tracked_count;
    unsigned char field5c4[5];
    unsigned char updated;
} ParticleState;

extern ParticleState D_01F695A8;
extern void DRAW_GetTextureSize__FPiT0i(int *, int *, int);

/* Allocate a particle system, or reuse an eligible empty system if allowed. */
int func_01E7A5D0(const ParticleConfig *config, unsigned char reuse)
{
    ParticleState *state = &D_01F695A8;
    int index = state->count;
    ParticleSystem *system = state->systems + index;
    int pages = 4096 / config->slots;
    ParticleNode *head;
    int width, height;

    if (index < 32) {
        state->count = index + 1;
    } else {
        if (!reuse)
            return -1;
        do {
            --system;
            if (system == state->systems)
                return -1;
            head = &system->head;
        } while (!(system->config.flags & 1) ||
                 system->head.link3 != head || head->link1 != head);
        index = system - state->systems;
    }

    DRAW_GetTextureSize__FPiT0i(&width, &height, config->texture & 0x7ff);
    system->config = *config;
    head = &system->head;
    system->width = width;
    head->link0 = head;
    system->height = height;
    system->page = pages - 1;
    head->link2 = head;
    head->link3 = head;
    system->index = index;
    system->field22 = 0;
    head->link1 = head;
    state->updated = 1;
    if (config->track_index)
        state->tracked[state->tracked_count++] = index;
    return index;
}
