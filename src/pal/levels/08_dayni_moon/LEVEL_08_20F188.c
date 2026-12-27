/* RAC5 role
 * Symbol: func_20F188
 * Name: UpdateTorsoArrival
 * Kind: inferred
 * Subsystem: Effects / Timed object effects
 * Confidence: medium
 * Behavior: Waits for a spawn result in state one. Other paths count down before
 *   spawning at a threshold of 0.12 or starting an effect with optional sound. Updates
 *   the fade on every path.
 * Evidence: The electro, ram and saw torso updates share this handler.
 *   SpawnObjectInArea follows a decrease in the shared count and success paths select
 *   state three.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x2106F8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float m[16];
} Mat;

typedef struct {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Rec;

typedef struct {
    char pad00[0x20];
    int w20;
    char pad24[4];
    unsigned char b28;
    unsigned char state;
    char pad2A[2];
    int w2C;
} Obj;

extern Rec *D_003E54A4;
extern int D_00252A6C;

extern int func_1FDD68(Mat *m, void *q);
extern void func_1FD128(Mat *a, Mat *b, void *q);
extern void func_082C38(Obj *o);
extern void func_088940(Mat *m, Rec *r, int *out, int e, int f, int g, int h, int i, float a, float b, float c, float d);

struct Obj;
extern struct Obj *func_1FDBF0(int tbl, int b, int c, float f, int d);
extern void func_20EA18(char *a0, void *a1);

void func_20F188(Obj *obj, Mat *m, void *q, float dt)
{
    Mat buf;
    int r;
    int *out;

    if (obj->state == 1) {
        r = func_1FDD68(m, q);
        if (r != 0) {
            func_1FDBF0((int)m, (int)q, (int)m, (0.33333334f * STEP), r);
            obj->state = 3;
        }
    } else if (obj->state != 3) {
        if (obj->w2C == 0) {
            if (obj->state == 0) {
                if (0.12f <= dt) {
                    buf.m[8] = m->m[8];
                    buf.m[9] = m->m[9];
                    buf.m[10] = m->m[10];
                    buf.m[11] = m->m[11];
                    buf.m[0] = m->m[0];
                    buf.m[1] = m->m[1];
                    buf.m[2] = m->m[2];
                    buf.m[3] = m->m[3];
                    buf.m[4] = m->m[4];
                    buf.m[5] = m->m[5];
                    buf.m[6] = m->m[6];
                    buf.m[7] = m->m[7];
                    buf.m[12] = m->m[12];
                    buf.m[13] = m->m[13];
                    buf.m[14] = m->m[14];
                    buf.m[15] = m->m[15];
                    buf.m[12] = buf.m[12] + buf.m[8];
                    buf.m[13] = buf.m[13] + buf.m[9];
                    buf.m[14] = buf.m[14] + buf.m[10];
                    D_00252A6C = D_00252A6C - 1;
                    func_1FD128(m, m, q);
                    obj->state = 3;
                }
            } else {
                func_082C38(obj);
                obj->b28 = 1;
                obj->state = 3;
                if (obj->w20 == 0) {
                    out = &obj->w20;
                    if (D_003E54A4 != 0) {
                        func_088940(m, D_003E54A4, out, 0, 0, 0, 0, 1, D_003E54A4->f14, D_003E54A4->f18, D_003E54A4->f1C, D_003E54A4->f20);
                    }
                }
            }
        } else {
            obj->w2C = obj->w2C - 1;
        }
    }
    func_20EA18((char *)obj, m);
}
