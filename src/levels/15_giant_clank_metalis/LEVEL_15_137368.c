/* RAC5 role
 * Symbol: func_137368
 * Name: UpdatePlaybackScreen
 * Kind: inferred
 * Subsystem: Playback screen / Progress
 * Confidence: medium
 * Behavior: Saves the current vector blocks of the global state as the
 *   previous ones, runs three update helpers and, when the progress value is
 *   zero or less, triggers entry 3 through func_136478. It then advances the
 *   progress by 5/3 per call up to 100 once the delay counter has run out,
 *   takes up to two identifiers from the source object and triggers each one
 *   unless the stop byte becomes set. Finally it writes the rounded-up
 *   progress and the limit of 100 to the display record and passes both to two
 *   setters.
 * Evidence: The identifiers come from a virtual call on the object at 0x68
 *   and -1 ends the list; ceilf and the constant 100 describe a percentage.
 *   What is being played and what the entries of func_136478 are is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x137368, LEVEL_21.REL + 0x137368; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x137368 */
typedef struct {
    float a, b, c;
} V3;

typedef struct {
    float f[12];
} F12;

typedef struct {
    char pad_00[0x96C];
    float f96C;
    float f970;
} Hud;

typedef struct {
    char pad_00[0x28];
    short adj;
    short pad_2A;
    int (*next)(void *self);
} VTable;

typedef struct {
    VTable *vt;
} Source;

typedef struct {
    char pad_00[4];
    Hud *hud;
    char pad_08[0x24];
    float f2C;
    unsigned char b30;
    char pad_31[0x37];
    Source *src;
    char pad_6C[0x14];
    unsigned char b80;
    char pad_81[3];
    V3 v84;
    V3 v90;
    F12 s9C;
    F12 sCC;
    char pad_FC[0x5C];
    float f158;
    char pad_15C[0x238];
    float f394;
} Game;

extern Game D_002F4F88;
extern void func_134BE0(void);
extern void func_1364E8(void);
extern void func_134EC8(void);
extern void func_136478(int id);
extern void func_136A88(void);
extern float ceilf(float x);
extern void func_097910(float value);
extern void func_097948(float value);
extern void func_135D00(void);

static __inline__ float *MinP(float *a, float *b)
{
    return (*a < *b) ? a : b;
}

static __inline__ int NextId(Source *s)
{
    return s->vt->next((char *)s + s->vt->adj);
}

void func_137368(void)
{
    float next;
    float limit;
    float k;
    int i;
    int r;

    D_002F4F88.v90 = D_002F4F88.v84;
    D_002F4F88.sCC = D_002F4F88.s9C;
    func_134BE0();
    func_1364E8();
    func_134EC8();
    if (D_002F4F88.b30 == 0 && D_002F4F88.f2C <= 0.0f)
        func_136478(3);
    k = 1.6666666f;
    if (D_002F4F88.f394 < 0.0f)
        k = 0.0f;
    D_002F4F88.f394 = D_002F4F88.f394 - 1.0f;
    next = D_002F4F88.f2C + k;
    limit = 100.0f;
    D_002F4F88.f2C = *MinP(&next, &limit);
    D_002F4F88.b80 = 0;
    i = 0;
    do {
        if (i > 1)
            break;
        r = NextId(D_002F4F88.src);
        if (r == -1)
            break;
        func_136478(r);
        if (D_002F4F88.b80 != 0)
            break;
        i++;
    } while (1);
    func_136A88();
    D_002F4F88.hud->f96C = ceilf(D_002F4F88.f2C);
    D_002F4F88.hud->f970 = 100.0f;
    func_097910(100.0f);
    func_097948(D_002F4F88.f2C);
    D_002F4F88.f158 = D_002F4F88.f158 - 1.0f;
    func_135D00();
}
