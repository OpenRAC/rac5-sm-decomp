/* RAC5 role
 * Symbol: func_18AEB8
 * Name: ActivateOceanSound
 * Kind: descriptive
 * Subsystem: Audio / Positional sounds
 * Confidence: high
 * Behavior: Rebases eight optional offsets and looks up the ocean sounds for the
 *   current level. Requires a primary sound, adds a second in levels one and two and
 *   saves a third in level two.
 * Evidence: The Level01OceanSound callback uses func_127EC8 for each sound key. A
 *   missing primary returns zero. The individual sound names are unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x18C320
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

extern unsigned char *D_0020F9F4;
extern int D_00223780;
extern int D_0021145C;
extern struct GDE_Sound *func_127EC8(unsigned int value);

int func_18AEB8(struct Obj *o)
{
    unsigned int *p;
    struct Rec *rec;
    unsigned int i;
    unsigned int j;
    char *q;

    p = o->tab;
    for (i = 0; i < 4; i++) {
        if (*(unsigned int *)((char *)p + i * 4) != 0) {
            *(unsigned int *)((char *)p + i * 4) = (unsigned int)D_0020F9F4 + *(unsigned int *)((char *)p + i * 4);
        }
    }
    q = (char *)p + 16;
    for (j = 0; j < 4; j++) {
        if (*(unsigned int *)(q + j * 4) != 0) {
            *(unsigned int *)(q + j * 4) = (unsigned int)D_0020F9F4 + *(unsigned int *)(q + j * 4);
        }
    }
    rec = o->rec;
    rec->w8 = 0;
    if (D_00223780 == 1) {
        {
            struct GDE_Sound *resolved_sound = func_127EC8(0xBB0A8211u);
            rec->w4 = (int)resolved_sound;
        }
        {
            struct GDE_Sound *resolved_sound = func_127EC8(0xCB4B3756u);
            rec->w8 = (int)resolved_sound;
        }
    } else if (D_00223780 == 2) {
        {
            struct GDE_Sound *resolved_sound = func_127EC8(0x9E07166Eu);
            rec->w4 = (int)resolved_sound;
        }
        {
            struct GDE_Sound *resolved_sound = func_127EC8(0x436CFFFBu);
            rec->w8 = (int)resolved_sound;
        }
        {
            struct GDE_Sound *resolved_sound = func_127EC8(0x45A9B0E7u);
            D_0021145C = (int)resolved_sound;
        }
    } else {
        {
            struct GDE_Sound *resolved_sound = func_127EC8(0xE52F5FC1u);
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
