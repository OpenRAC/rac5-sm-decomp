/* RAC5 role
 * Symbol: func_176098
 * Name: InitializeDecayTables
 * Kind: descriptive
 * Subsystem: Level initialization
 * Confidence: medium
 * Behavior: Sets a default vector and four records for a nonzero request with
 *   priority 0xFFFF.
 * Evidence: The expf results are written with the rates to globals starting
 *   at D_0039F1F8. Their consumers are uncertain.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1773E8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern float expf(float x);
extern void *memset(void *p, int c, unsigned int n);

typedef struct {
    float v[7];
} Rec;

extern float D_0039F1E8[4];
extern float D_0039F1F8;
extern Rec D_0039F200;
extern Rec D_0039F220;
extern Rec D_0039F240;
extern Rec D_0039F260;

void func_176098(int a, int b)
{
    Rec r;
    float *e;
    Rec *p1;
    Rec *p2;
    Rec *p3;
    Rec *p4;

    if (b != 0xFFFF)
        return;
    if (a == 0)
        return;
    D_0039F1E8[0] = 0.0f;
    D_0039F1E8[3] = 1.0f;
    D_0039F1E8[2] = 0.0f;
    D_0039F1E8[1] = 0.0f;
    e = &D_0039F1F8;
    p1 = &D_0039F200;
    p2 = &D_0039F220;
    p3 = &D_0039F240;
    p4 = &D_0039F260;
    *e = expf(-(0.5f * STEP));

    memset(&r, 0, sizeof(r));
    r.v[0] = 0.08f;
    r.v[1] = 0.32f;
    r.v[2] = (0.5f * STEP);
    r.v[3] = expf(-(0.5f * STEP));
    r.v[4] = (0.20943953096866608f * STEP);
    r.v[5] = (0.5f * STEP);
    r.v[6] = expf(-(0.5f * STEP));
    *p1 = r;

    memset(&r, 0, sizeof(r));
    r.v[0] = 0.08f;
    r.v[1] = 0.32f;
    r.v[2] = (0.5f * STEP);
    r.v[3] = expf(-(0.5f * STEP));
    r.v[4] = (0.10471976548433304f * STEP);
    r.v[5] = (0.5f * STEP);
    r.v[6] = expf(-(0.5f * STEP));
    *p2 = r;

    memset(&r, 0, sizeof(r));
    r.v[2] = (0.5f * STEP);
    r.v[3] = expf(-(0.5f * STEP));
    *p3 = r;

    memset(&r, 0, sizeof(r));
    r.v[2] = (0.5f * STEP);
    r.v[3] = expf(-(0.5f * STEP));
    r.v[4] = (0.05235988274216652f * STEP);
    r.v[5] = (0.5f * STEP);
    r.v[6] = expf(-(0.5f * STEP));
    *p4 = r;
}
