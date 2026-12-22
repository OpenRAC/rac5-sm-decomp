/* RAC5 role
 * Symbol: func_17FF10
 * Name: ActivateHeartPulse
 * Kind: descriptive
 * Subsystem: Inside Clank / Heart pulse
 * Confidence: medium
 * Behavior: Clears the 0x260 byte record of the object, then fills two
 *   tables of eight random floats: one between 1.0 and 1.5 and one between
 *   about 0.93 and 1.07. It sets the values at 0x25C and 0x00 of the record to
 *   4.5 and 2.0, plays the sound in D_001F2508 at the object with the values
 *   stored in that sound when there is one, and returns 1.
 * Evidence: The body is Lvl09HeartPulse::activate in the class table.
 *   func_07D450 is the routine that starts a positional sound for an object.
 *   The loop counts to 19 but only its first eight passes write. What the two
 *   tables stand for is not known from this body.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x17FF10; one complete USA placement
 */

/* LEVEL_09.REL:0x17FF10 */
typedef struct Rec {
    float f00;
    char pad04[0x21C - 4];
    float tbl_a[8];
    float tbl_b[8];
    float f25C;
    char pad260[0x40];
} Rec;

typedef struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float attenuation;
    float range;
} Sound;

struct SoundSlot {
    Sound *sound;
};

typedef struct Obj {
    char pad00[0x45];
    unsigned char state_45;
    char pad46[0x12];
    Rec *rec_58;
} Obj;

extern struct SoundSlot D_001F2508;
extern void *memset(void *p, int c, unsigned n);
extern int rand(void);
extern void func_07D450(void *object, Sound *sound, void **voice, int loop, int c4, int b1, int priority, int b0, float volume, float pitch, float attenuation, float range);

int func_17FF10(Obj *o)
{
    Rec *r;
    unsigned int i;
    float k;
    float a;
    float b;
    float c;
    float d;

    r = o->rec_58;
    o->state_45 = 0;
    a = 1.0f;
    b = 0.5f;
    memset(r, 0, 0x260);
    k = 4.656613e-10f;
    c = 0.93f;
    d = 0.14000004529953003f;
    for (i = 0; i < 19; i++) {
        if (i < 8) {
            r->tbl_a[i] = (float)rand() * k * b + a;
            r->tbl_b[i] = (float)rand() * k * d + c;
        }
    }
    r->f25C = 4.5f;
    r->f00 = 2.0f;
    if (D_001F2508.sound != 0) {
        func_07D450(o, D_001F2508.sound, 0, 0, 0, 0, 0, 1, D_001F2508.sound->volume, D_001F2508.sound->pitch,
                    D_001F2508.sound->attenuation, D_001F2508.sound->range);
    }
    return 1;
}
