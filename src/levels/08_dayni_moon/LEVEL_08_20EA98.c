/* RAC5 role
 * Symbol: func_20EA98
 * Name: StepSpawnEffect
 * Kind: inferred
 * Subsystem: Actors / Spawn
 * Confidence: medium
 * Behavior: Runs one step of a small effect state. State 0 copies the
 *   transform, moves it one unit along its third axis with a direction given
 *   by the sign of the last argument, lowers the count D_00252A6C and creates
 *   an object there with func_1FD128. State 2 calls func_082C38 and starts a
 *   positional sound when none is attached. Every state ends in state 3.
 * Evidence: func_1FD128 creates an object from a fixed class at a transform,
 *   and links it to the owner and the extra argument. func_088940 starts a
 *   positional sound with the four floats of the record D_003E54A4. The class
 *   of the created object is not named.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x20EA98; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x20EA98 */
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
} Obj;

extern Rec *D_003E54A4;
extern int D_00252A6C;

extern void func_082C38(Obj *o);
extern void func_088940(Mat *m, Rec *r, int *out, int e, int f, int g, int h, int i, float a, float b, float c, float d);
extern void *func_1FD128(Mat *buf, Mat *m, void *target);

void func_20EA98(Obj *obj, Mat *m, void *target, float sign)
{
    Mat buf;
    float dx;
    float dy;
    float dz;
    int *out;

    switch (obj->state) {
    case 0:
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
        if (0.0f <= sign) {
            dx = -buf.m[8];
            dy = -buf.m[9];
            dz = -buf.m[10];
            buf.m[12] = buf.m[12] + dx;
            buf.m[13] = buf.m[13] + dy;
            buf.m[14] = buf.m[14] + dz;
        } else {
            buf.m[12] = buf.m[12] + buf.m[8];
            buf.m[13] = buf.m[13] + buf.m[9];
            buf.m[14] = buf.m[14] + buf.m[10];
        }
        D_00252A6C = D_00252A6C - 1;
        func_1FD128(&buf, m, target);
        break;
    case 1:
        break;
    case 2:
        func_082C38(obj);
        obj->b28 = 1;
        obj->state = 3;
        if (obj->w20 != 0) {
            return;
        }
        out = &obj->w20;
        if (D_003E54A4 == 0) {
            return;
        }
        {
            Rec *r = D_003E54A4;
            float c = r->f1C;
            float d = r->f20;
            func_088940(m, r, out, 0, 0, 0, 0, 1, r->f14, r->f18, c, d);
        }
        return;
    default:
        break;
    }
    obj->state = 3;
}
