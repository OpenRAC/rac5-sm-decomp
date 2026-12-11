/* USA LEVEL_01:038E78, 480-byte candidate; measured 11 December 2026.
 * Profile sdk991111, assembler gnu-ee-trial; options: default.
 * Compiled 480 bytes: 30 differing words, all in the frame size and the register saves and
 * restores; first difference +0x0. No matching credit.
 * Remaining issue: compiler route. Under sdk991111 every word after the prologue matches:
 * the loop keeps the 0x34 stride, the compared index 1 and the high half of the second
 * offset in s6, s7 and fp. That profile spaces the saves 16 bytes apart (0xE0 frame) where
 * retail uses doubleword slots (0x90). The pinned profile has the retail frame but hoists
 * the two high halves instead (472 bytes, 18 of 118 words). The two offsets are declared as
 * arrays so their loads stay after the first store, as in retail.
 * Reopen with a qualified route that combines the SDK loop-invariant choice with doubleword
 * save slots, or a source form that moves the pinned choice.
 */

/* LEVEL_01:0x038E78 -- for each of six attached parts, fetches its bone matrix and either applies an override transform (shifting it for the second part) or scales the translation by the part's state scale, applies the owner transform and lifts the part. */
typedef struct {
    float f[16];
} Mat;

typedef struct {
    char pad00[0x10];
    float scale;
} Info;

typedef struct {
    char pad00[0x1C];
    Info *info;
} Data;

typedef struct {
    int pad00;
    Data *data;
    char pad08[0x2C];
} State;

typedef struct {
    int pad00;
    State *states;
} Class;

typedef struct {
    Mat mat;
    Class *cls;
    unsigned char state;
} Part;

typedef struct {
    char pad000[0x5B8];
    Part *parts[6];
    char pad5D0[0x3C4];
    float lift;
} Owner;

extern unsigned int D_0020E3C8[6];
extern float D_001F471C[];
extern float D_001F4720[];

extern Mat *func_08BCC8(unsigned int index, int enabled);
extern void func_125128(Part *dst, Mat *src, Mat *xform);

void func_038E78(Owner *self, Mat *xform, Mat *over)
{
    unsigned int i;
    Mat m;
    Mat *bone;

    for (i = 0; i < 6; i++) {
        if (self->parts[i] != 0) {
            bone = func_08BCC8(D_0020E3C8[i], 1);
            if (bone != 0) {
                m = *bone;
                if (over != 0) {
                    if (i == 1) {
                        over->f[12] += D_001F471C[0];
                        over->f[14] += D_001F4720[0];
                    }
                    func_125128(self->parts[i], &m, over);
                } else {
                    Part *p = self->parts[i];
                    float s = p->cls->states[p->state].data->info->scale;
                    m.f[12] *= s;
                    m.f[13] *= s;
                    m.f[14] *= s;
                    func_125128(p, &m, xform);
                    self->parts[i]->mat.f[13] += self->lift;
                }
            }
        }
    }
}
