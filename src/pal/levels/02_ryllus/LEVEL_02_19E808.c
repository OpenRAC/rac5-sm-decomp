/* RAC5 role
 * Symbol: func_19E808
 * Name: ActivateOceanSound
 * Kind: descriptive
 * Subsystem: Audio / Positional sounds
 * Confidence: high
 * Behavior: Rebases eight optional offsets and looks up the ocean sounds for the
 *   current level. Requires a primary sound, adds a second in levels one and two and
 *   saves a third in level two.
 * Evidence: The Level01OceanSound callback uses func_12A068 for each sound key. A
 *   missing primary returns zero. The individual sound names are unknown.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x19FC88
 */
struct Rec {
    int w0;
    int w4;
    int w8;
    int wC;
};

struct Obj {
    char pad00[0x54];
    unsigned int *tab;
    struct Rec *rec;
    char pad5C[0x14];
    float f70;
};

extern unsigned char *D_0021BD54;
extern int D_0022F770;
extern int D_0021D5BC;
extern struct GDE_Sound *func_130418(unsigned int value);

int func_19E808(struct Obj *o)
{
    unsigned int *p;
    struct Rec *rec;
    unsigned int i;
    unsigned int j;
    char *q;

    p = o->tab;
    for (i = 0; i < 4; i++) {
        if (*(unsigned int *)((char *)p + i * 4) != 0) {
            *(unsigned int *)((char *)p + i * 4) = (unsigned int)D_0021BD54 + *(unsigned int *)((char *)p + i * 4);
        }
    }
    q = (char *)p + 16;
    for (j = 0; j < 4; j++) {
        if (*(unsigned int *)(q + j * 4) != 0) {
            *(unsigned int *)(q + j * 4) = (unsigned int)D_0021BD54 + *(unsigned int *)(q + j * 4);
        }
    }
    rec = o->rec;
    rec->w8 = 0;
    if (D_0022F770 == 1) {
        {
            struct GDE_Sound *resolved_sound = func_130418(0xBB0A8211u);
            rec->w4 = (int)resolved_sound;
        }
        {
            struct GDE_Sound *resolved_sound = func_130418(0xCB4B3756u);
            rec->w8 = (int)resolved_sound;
        }
    } else if (D_0022F770 == 2) {
        {
            struct GDE_Sound *resolved_sound = func_130418(0x9E07166Eu);
            rec->w4 = (int)resolved_sound;
        }
        {
            struct GDE_Sound *resolved_sound = func_130418(0x436CFFFBu);
            rec->w8 = (int)resolved_sound;
        }
        {
            struct GDE_Sound *resolved_sound = func_130418(0x45A9B0E7u);
            D_0021D5BC = (int)resolved_sound;
        }
    } else {
        {
            struct GDE_Sound *resolved_sound = func_130418(0xE52F5FC1u);
            rec->w4 = (int)resolved_sound;
        }
    }
    if (rec->w4 == 0) {
        return 0;
    }
    rec->w0 = 0;
    rec->wC = 0;
    o->f70 = 7.0f;
    return 1;
}
