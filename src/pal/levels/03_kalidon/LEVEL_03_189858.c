/* RAC5 role
 * Symbol: func_189858
 * Name: UpdateVoiceLines
 * Kind: descriptive
 * Subsystem: Audio / Voice lines
 * Confidence: high
 * Behavior: While the listener is inside the object's trigger zone it
 *   chooses the random odds for the current stage; when the listener leaves,
 *   the odds are cleared. For language IDs 0 and 7 through 12,
 *   with odds set and the delay at 0, it plays the next
 *   line of the stage's list with SND_PlayATRAC, after a random check for
 *   every line but the first, then restarts the delay. Otherwise it counts the
 *   delay down by one.
 * Evidence: The class table names this slot LevelVOLines::update; the volume
 *   is 1024 divided by g_vo_vol_range and the list comes from D_00221048 by
 *   stage number. That D_002336F0 is the stage number is inferred from its use
 *   as the table index.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x18ACC8
 */

/* LEVEL_03.REL:0x18ACC8 */
typedef struct ATRACInstance ATRACInstance;

extern ATRACInstance *play_atrac(const char *name, int *out, float volume, unsigned char loop)
    __asm__("SND_PlayATRAC__FPCcPifb");

typedef struct {
    unsigned int count;
    int pad04;
    char **names;
} Lines;

typedef struct {
    int delay;
    int odds;
    int line[16];
    unsigned int played;
} Seq;

typedef struct {
    void *zone;
} Rec;

typedef struct {
    char pad00[0x45];
    unsigned char active;
    char pad46[0x54 - 0x46];
    Rec *rec;
    Seq *seq;
} Obj;

typedef struct {
    char pad00[0x30];
    float pos[3];
} Cam;

typedef struct {
    char pad00[0x3C];
    int language;
} Settings;
extern Settings *D_0020C62C;
extern int rand(void);
extern int D_002336F0;
extern int D_00220FE0;
extern int D_00220FDC;
extern int D_00221174;
extern Lines D_00221048[];
extern float g_vo_vol_range;
extern Cam D_0024FFC0;

extern void *func_1D68A8(void *zone, float *point);

static __inline__ unsigned int NextLine(Lines *l, Seq *s)
{
    unsigned int k = s->played % l->count;

    if (k == 0 && s->played != 0) {
        k = 1;
        s->played++;
    }
    return k;
}

static __inline__ char *LineName(Lines *l, Seq *s)
{
    return l->names[s->line[NextLine(l, s)]];
}

static __inline__ void PlayNext(Lines *lines, Seq *s)
{
    Lines *l = lines;

    play_atrac(LineName(l, s), 0, 1024.0f / g_vo_vol_range, 1);
    s->delay = D_00221174;
    s->played++;
}

void func_189858(Obj *o)
{
    Seq *s;
    Lines *l;
    int n;
    int d;
    Cam *cam;
    int enabled;
    int language;

    s = o->seq;
    cam = &D_0024FFC0;
    if (func_1D68A8(o->rec->zone, cam->pos) != 0) {
        if (o->active == 0) {
            if (D_002336F0 == 3)
                s->odds = D_00220FE0;
            else if (D_002336F0 == 6)
                s->odds = D_00220FDC;
            o->active = 1;
        }
    } else if (o->active == 1) {
        s->odds = 0;
        o->active = 0;
    }
    enabled = 0;
    language = D_0020C62C->language;
    if (language == 0 || language == 7 || language == 8 || language == 9 ||
        language == 10 || language == 11 || language == 12)
        enabled = 1;
    n = s->odds;
    d = s->delay;
    if (n != 0 && d == 0 && D_00221048[D_002336F0].count != 0 && enabled) {
        l = &D_00221048[D_002336F0];
        if (s->played != 0 && rand() % n != 0)
            return;
        PlayNext(l, s);
    } else if (d != 0) {
        s->delay = d - 1;
    }
}
