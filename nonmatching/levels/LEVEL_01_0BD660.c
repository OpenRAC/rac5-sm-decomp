/* USA LEVEL_01.REL:0x0BD660. Retained C hypothesis.
 * GNU EE (pinned, gnu-ee-trial) links 1440 bytes against 1652.
 * First differing word at +0x4 in the linked body.
 * Reopen with the transition branches separated by the original state checks
 * and the angle-wrap paths kept distinct. Review the packed page-base addends.
 */
typedef struct {
    int left, top, right, bottom;
} MenuRect;

extern int D_001FCAA4, D_001FCAA8;
extern float D_001FCAAC, D_001FCAB0, D_001FCAB4, D_001FCAB8, D_001FCABC;
extern int D_001FCAC0, D_001FCAC4, D_001FCAC8, D_001FCACC;
extern int D_001FCAD0, D_001FCAD4, D_001FCAD8, D_001FCADC;
extern float D_001FCAE0;

extern unsigned int func_088020(int);
extern int func_087FC8(int);
extern int func_0B6020(int);
extern void func_01A828(int, int);
extern int func_0BCA80(int);
extern int func_0AE708(int, void *, float);
extern int func_0A86B0(char *);
extern void func_0BD5B8(void);
extern float func_000768(void);
extern void func_0BD590(void);

void func_0BD660(void)
{
    MenuRect rect;
    unsigned int pressed;
    unsigned int held;
    float progress;
    float squared;
    float blend;
    float angle;
    float next;
    int row;
    int absolute_row;

    if (D_001FCAA8 != 2) {
        if (D_001FCAA8 >= 2 && D_001FCAA8 < 5) {
            D_001FCAB4 += D_001FCABC;
            if (D_001FCAB4 > 1.0f)
                D_001FCAB4 = 1.0f;

            progress = D_001FCAB4;
            if (progress <= 0.0001f) {
                D_001FCAD0 = D_001FCAD4;
            } else if (progress >= 0.999f) {
                D_001FCAD0 = D_001FCAD8;
            } else {
                squared = progress * progress;
                blend = (squared * -2.0f) * progress + squared * 3.0f;
                D_001FCAD0 = D_001FCAD4 +
                    (int)((float)(D_001FCAD8 - D_001FCAD4) * blend);
            }
            if (__builtin_fabsf(progress - 1.0f) <= 0.00001f) {
                D_001FCAB4 = 0.0f;
                D_001FCAA8 = 2;
            }
        }
    } else if (D_001FCAA4 != 2) {
        if (D_001FCAA4 >= 0 && D_001FCAA4 < 2) {
            progress = D_001FCAB4 + D_001FCAB8;
            D_001FCAB4 = progress;
            if (progress <= 0.0001f) {
                next = D_001FCAAC;
            } else if (progress >= 0.999f) {
                next = D_001FCAB0;
            } else {
                squared = progress * progress;
                blend = (squared * -2.0f) * progress + squared * 3.0f;
                next = (D_001FCAB0 - D_001FCAAC) * blend + D_001FCAAC;
            }
            if (progress >= 1.0f) {
                D_001FCAB4 = 0.0f;
                D_001FCAA4 = 2;
            }
            D_001FCAC0 = (int)next;
        }
    } else {
        pressed = func_088020(0x6b10);
        held = func_087FC8(0x6b10);
        if (held & 0x300) {
            if (held & 0x200)
                angle = D_001FCAE0 + 0.10000001f;
            else
                angle = D_001FCAE0 - 0.10000001f;
            D_001FCAE0 = angle;
            if (angle < -3.1415927f)
                D_001FCAE0 = 3.1415927f - (-3.1415927f - angle);
            else if (angle > 3.1415927f)
                D_001FCAE0 = (angle - 3.1415927f) + -3.1415927f;
        }

        if (pressed & 8) {
            func_0B6020(0);
            func_0B6020(7);
            func_01A828(4, 0);
        } else if (pressed & 0x1000) {
            func_0B6020(0);
            func_0B6020(7);
            func_0BCA80(3);
        } else if (pressed & 0x10) {
            D_001FCAAC = (float)D_001FCAC0;
            if (--D_001FCAC4 < 0)
                D_001FCAC4 = 3;
            func_0AE708(D_001FCAC4 + 0x159, &rect, 0.0f);
            next = (float)func_0A86B0((char *)&rect);
            D_001FCAA4 = 0;
            D_001FCAB0 = next;
            func_0B6020(8);
        } else if (pressed & 0x40) {
            D_001FCAAC = (float)D_001FCAC0;
            if (++D_001FCAC4 >= 4)
                D_001FCAC4 = 0;
            func_0AE708(D_001FCAC4 + 0x159, &rect, 0.0f);
            next = (float)func_0A86B0((char *)&rect);
            D_001FCAA4 = 1;
            D_001FCAB0 = next;
            func_0B6020(8);
        } else if (pressed & 0x80) {
            row = --D_001FCAC8;
            absolute_row = row + D_001FCADC;
            if (row < 0) {
                D_001FCAC8 = 0;
                if (absolute_row >= 0) {
                    D_001FCAD8 = D_001FCAD0 - 45;
                    D_001FCAD4 = D_001FCAD0;
                    D_001FCAA8 = 3;
                    --D_001FCADC;
                    D_001FCAB4 = 0.0f;
                }
            }
        } else if (pressed & 0x20) {
            row = ++D_001FCAC8;
            absolute_row = row + D_001FCADC;
            if (row >= 5) {
                D_001FCAC8 = 4;
                if (absolute_row < 7) {
                    D_001FCAD4 = D_001FCAD0;
                    D_001FCAD8 = D_001FCAD0 + 45;
                    D_001FCAA8 = 4;
                    ++D_001FCADC;
                    D_001FCAB4 = 0.0f;
                }
            }
        } else if (pressed & 0x4000) {
            func_0BD5B8();
        }
    }

    D_001FCACC = (int)((func_000768() + 0.001f) * 100.0f);
    func_0BD590();
}
