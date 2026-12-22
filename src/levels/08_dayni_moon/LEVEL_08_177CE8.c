/* RAC5 role
 * Symbol: func_177CE8
 * Name: ActivateDayNightController
 * Kind: descriptive
 * Subsystem: Environment / Day and night
 * Confidence: high
 * Behavior: Turns four stored resource offsets into pointers and stops with
 *   0 when one is missing or not loaded. Finds three entries by name hash in
 *   the level table and stores them, stopping with 0 when one is missing.
 *   Copies three starting bytes from the data of the second resource, resets
 *   the timer, phase and state, sets a range of 1800 and turns on the colour
 *   multiply render effect with a default colour. Returns 1.
 * Evidence: The class callback table names this body
 *   DayNightController::activate and the two written globals carry the names
 *   of the colour multiply effect. Reading the three bytes as a colour, and
 *   the resources as textures, is inferred from their use; the hashes are not
 *   decoded.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x177CE8; one complete USA placement
 */

/* LEVEL_08.REL:0x177CE8 */
typedef struct Texture {
    char pad_00[0x40];
    int loaded;
    char pad_44[0x10];
    unsigned char *data;
} Texture;

typedef struct Entry {
    char pad_00[0x24];
    int hash;
    char pad_28[0x1C];
} Entry;

typedef struct Table {
    char pad_00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct Textures {
    Texture *t0;
    Texture *t1;
    Texture *t2;
    Texture *t3;
} Textures;

typedef struct Cycle {
    int w00;
    Entry *e04;
    Entry *e08;
    Entry *e0C;
    float scale;
    unsigned short time;
    unsigned char phase;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char b1A;
} Cycle;

typedef struct Obj {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Textures *textures;
    Cycle *cycle;
    char pad_5C[0x14];
    float range;
} Obj;

extern Table *D_0024FC50;
extern int D_0024FC54;
extern const unsigned int D_0026A5A4;
extern unsigned char g_RENDEREFFECT_COLORMUL_Enable;
extern unsigned int g_RENDEREFFECT_COLORMUL_Color;

static __inline__ Entry *FindEntry(Table *t, int hash)
{
    unsigned int i;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].hash == hash)
            return &t->entries[i];
    }
    return 0;
}

static __inline__ int Resolve(Texture **ref)
{
    Texture *texture;

    if (*ref == 0)
        return 0;
    texture = (Texture *)(D_0024FC54 + (int)*ref);
    if (texture->loaded == 0) {
        *ref = 0;
        return 0;
    }
    *ref = texture;
    return 1;
}

int func_177CE8(Obj *o)
{
    Textures *textures;
    Cycle *cycle;
    unsigned char *data;

    textures = o->textures;
    cycle = o->cycle;
    if (Resolve(&textures->t0) == 0)
        return 0;
    if (Resolve(&textures->t2) == 0)
        return 0;
    if (Resolve(&textures->t3) == 0)
        return 0;
    cycle->e04 = FindEntry(D_0024FC50, 0x7189465F);
    if (cycle->e04 == 0)
        return 0;
    cycle->e08 = FindEntry(D_0024FC50, 0x4FF0E803);
    if (cycle->e08 == 0)
        return 0;
    cycle->e0C = FindEntry(D_0024FC50, 0xB2C32519);
    if (cycle->e0C == 0)
        return 0;
    if (Resolve(&textures->t1) == 0)
        return 0;
    data = textures->t1->data;
    cycle->r = data[0xC];
    cycle->g = data[0xD];
    cycle->b = data[0xE];
    o->range = 1800.0f;
    cycle->phase = 0;
    cycle->time = 0;
    g_RENDEREFFECT_COLORMUL_Enable = 1;
    o->state = 0;
    g_RENDEREFFECT_COLORMUL_Color = D_0026A5A4;
    cycle->scale = 1.0f;
    cycle->b1A = 0;
    return 1;
}
