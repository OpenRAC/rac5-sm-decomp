/* RAC5 role
 * Symbol: func_003868
 * Name: UpdateCameraAxes
 * Kind: descriptive
 * Subsystem: Camera / Orientation
 * Confidence: high
 * Behavior: Turns the camera's up vector toward the reference vector with
 *   func_0FFC98 and rebuilds the other two axes from it with func_103F00. When
 *   flag bit 15 is set and bit 16 is clear it requests a turn to the measured
 *   heading with func_003268. It then clears three one-frame flag bits. While
 *   bit 12 is clear and bit 10 is set it counts the frames in which input mask
 *   0x1802 is held, and a release after one to three frames stores the measured
 *   heading and sets flag bit 8. When bit 8 is set, or any of five state words
 *   is 3, it resets the camera with func_002350.
 * Evidence: func_002128 returns the heading of a vector in the camera's axes
 *   through atan2f, func_078D70 returns the input record whose flag 0x100 is
 *   tested, and D_0019C15C is the camera record used by the frame update. The
 *   names of the five state words are not known.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x003868
 */

/* LEVEL_18.REL:0x003868 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Hit {
    char pad00[4];
    unsigned int flags;
} Hit;

typedef struct Camera {
    char pad00[0x20];
    float v20[3];
    char pad2C[0x40 - 0x2C];
    unsigned long flags;
    char pad48[0x50 - 0x48];
    float v50[1];
    float v54[3];
    float v60[3];
    float v6C[3];
    char pad78[0x88 - 0x78];
    int s88;
    char pad8C[0x9C - 0x8C];
    int s9C;
    char padA0[0xA8 - 0xA0];
    float fA8;
    int fAC;
    int sB0;
    char padB4[0xBC - 0xB4];
    int fBC;
    char padC0[0xC4 - 0xC0];
    int sC4;
    char padC8[0x1D8 - 0xC8];
    float v1D8[3];
    char pad1E4[0x1F4 - 0x1E4];
    int s1F4;
    char pad1F8[0x264 - 0x1F8];
    int cnt264;
} Camera;

extern Camera *D_0019C15C[1];
extern float D_001DABA0;

extern void func_0FFC98(float a, float b, float *p60, float *p50, float *p44, float *p20);
extern void func_103F00(float *x, float *z, const float *up, const float *hint, const float *other);
extern float func_002128(float *a, float *b);
extern void func_003268(float a, float b, int c, int d);
extern Hit *func_078D70(int id);
extern void func_002350(void);

#define CAM (D_0019C15C[0])
#define BIT(v, n) ((unsigned char)((v) >> (n)) & 1)

static __inline__ void SetUp(float *axes, const float *up)
{
    float *d;

    func_103F00(axes, axes + 6, up, axes + 6, axes);
    d = axes + 3;
    d[0] = up[0];
    d[1] = up[1];
    d[2] = up[2];
}

void func_003868(void)
{
    Hit *h;
    float a;

    func_0FFC98((0.33333334f * STEP), D_001DABA0, CAM->v60, CAM->v50, (float *)((char *)CAM + 0x44), CAM->v20);
    SetUp(CAM->v54, CAM->v60);
    if (BIT(CAM->flags, 15) != 0 && BIT(CAM->flags, 16) == 0) {
        a = func_002128(CAM->v1D8, CAM->v54);
        func_003268(a, 1.0f, CAM->fAC, 3);
    }
    CAM->flags &= ~0x4000;
    CAM->flags &= ~0x8000;
    CAM->flags &= ~0x40;
    if (BIT(CAM->flags, 12) == 0) {
        if (BIT(CAM->flags, 10) != 0) {
            h = func_078D70(0x1802);
            if (h->flags & 0x100) {
                CAM->cnt264++;
            } else if ((unsigned int)(CAM->cnt264 - 1) < 3) {
                a = func_002128(CAM->v1D8, CAM->v54);
                CAM->fBC = 0;
                CAM->fA8 = a;
                CAM->flags |= 0x100;
                CAM->cnt264 = 0;
            }
        }
    }
    if (BIT(CAM->flags, 8) != 0 || CAM->s88 == 3 || CAM->s9C == 3 || CAM->sB0 == 3 || CAM->sC4 == 3 || CAM->s1F4 == 3) {
        func_002350();
    }
}
