/* RAC5 role
 * Symbol: func_062CE8
 * Name: CheckSwingGround
 * Kind: descriptive
 * Subsystem: Player / Ground
 * Confidence: medium
 * Behavior: On a normal ground hit, copy the stored contact position and save the height.
 *   Otherwise enter mode 3, set a delay of about 4.17 and clear vertical speed.
 * Evidence: UpdateModeState calls this with ProbeGround using 0.5 and 0.75. Only result
 *   zero takes the contact path, even though other results can indicate a surface.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x062E68
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct G { char pad0[0x20]; int mode; char pad1[4]; float val; };
extern struct G D_00242558;
extern int func_048330(float, float, char *, float *, int, char *, int);

static __inline__ void copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void func_062CE8(char *record)
{
    struct { char pad[0x40]; float value; char work[12]; } s;
    if (func_048330(0.5f, 0.75f, record, &s.value, 0, s.work, 0) == 0) {
        copy3((float *)(record + 0x30), (float *)(record + 0x344));
        *(float *)(record + 0x2e0) = s.value;
    } else {
        D_00242558.mode = 3;
        D_00242558.val = (5.0000996589660645f / STEP);
        *(int *)(record + 0x1b8) = 0;
    }
}
