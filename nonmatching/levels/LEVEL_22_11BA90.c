/* Initializes the AirRaceVent allocation slots and sound references.
 * USA LEVEL_22.REL at 0x11BA90. pinned/gnu-ee-trial with -O2 -G0.
 * LEVEL_22.REL at 0x11BA90, 296/300 bytes, 56 differing words, first at
 * +0x8.
 * The two placements have distinct allocator, sound and data bindings.
 * Reopen after recovering how the allocation loop keeps the shared state
 * base live and confirming the sound-handle type.
 */
typedef struct {
    void *buffer;
    float time;
    int active;
} Slot;

typedef struct {
    char pad0[0x14];
    float scale;
    float near;
    float far;
} Sound;

typedef struct {
    char pad0[0x80];
    Slot slots[6];
    unsigned int texture40;
    unsigned int texture224;
    int capacity;
    int active;
    int fieldD8;
    int fieldDC;
    int fieldE0;
    int fieldE4;
    char padE8[0x20];
    Sound *firstSound;
    Sound *secondSound;
    Sound *thirdSound;
} Vent;

typedef struct {
    char pad0[0x40];
    unsigned int type40;
    char pad44[0x1E0];
    unsigned int type224;
} Textures;

extern Vent D_002E7C08;
extern Textures D_001ED980;
extern char D_00178F90[];
extern void *func_0EB458(unsigned int align, unsigned int bytes, int type, char *file, unsigned int line);
extern int func_100C58(unsigned int name);

void func_11BA90(void)
{
    Vent *vent = &D_002E7C08;
    Slot *slot = vent->slots;
    int i = 5;

    vent->capacity = 18;
    vent->active = 0;
    do {
        slot->buffer = func_0EB458(16, 0x360, 0, D_00178F90, 550);
        slot->time = -1.0f;
        slot->active = 0;
        ++slot;
    } while (--i >= 0);

    vent->texture224 = (D_001ED980.type224 << 16) | 0xE0002051;
    vent->texture40 = (D_001ED980.type40 << 16) | 0xE0002051;
    vent->fieldD8 = 0;
    vent->fieldDC = 0;
    vent->fieldE0 = 0;
    vent->fieldE4 = 0;

    vent->firstSound = (Sound *)func_100C58(0xD423288A);
    if (vent->firstSound != 0) {
        vent->firstSound->far = 40.0f;
        vent->firstSound->near = 10.0f;
    }
    vent->secondSound = (Sound *)func_100C58(0x882ED1E1);
    vent->thirdSound = (Sound *)func_100C58(0xCCADDF16);
}
