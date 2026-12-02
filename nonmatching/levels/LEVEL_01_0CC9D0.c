/*
 * USA LEVEL_01.REL, func_0CC9D0.
 * 788 retail bytes, 776 linked bytes, first difference at +0x08.
 * Reopen when the shared controller exits and the angle wrapping schedule can be reproduced.
 */

struct Selection {
    int text;
    char pad04[0xcc];
    unsigned int row;
};

struct Row {
    int value;
    unsigned int price;
    int unused08;
    unsigned char flag;
    char pad0d[3];
};

extern int D_00202C54;
extern float D_00202C98;
extern struct Row D_00214210[];
extern char D_0032C118[];
extern char D_0032C1C0[];

extern unsigned int func_088020(int);
extern unsigned int func_087FC8(int);
extern int func_0B6020(int);
extern int func_0BCB20(void);
extern void func_01A828(int, int);
extern struct Selection *func_0BA408(void *);
extern unsigned int func_0284F0(void);
extern unsigned int func_0274B0(int, unsigned int);
extern void func_027480(int, unsigned char, unsigned char);
extern void func_0CD4F8(void);
extern char *func_1324B0(int);
extern int sprintf(char *, const char *, ...);
extern int func_0B96A8(void *, unsigned int);
extern void func_0D6F50(int, char *, char *, char *);
extern unsigned int func_0D6A58(void);
extern int func_028510(unsigned int);
extern void func_0274D0(int, unsigned char, unsigned char);
extern void func_0CDE58(void);

void func_0CC9D0(void)
{
    const float pi = 3.14159274f;
    const float step = 0.100000009f;
    unsigned int pressed;
    unsigned int held;
    unsigned int balance;
    unsigned int answer;
    int state;
    struct Selection *selected;
    struct Row *row;
    char *format;
    char *first;
    char *second;

    state = D_00202C54;
    if (state == 0) {
        pressed = func_088020(0x6b10);
        held = func_087FC8(0x6b10);

        if (pressed & 8) {
            func_0B6020(0);
            func_01A828(4, 0);
            return;
        }
        if (pressed & 0x1000) {
            func_0B6020(0);
            if (func_0BCB20())
                goto refresh;
            func_01A828(4, 0);
            return;
        }

        if (held & 0x200) {
            D_00202C98 += step;
            goto wrap_angle;
        }
        if (held & 0x100) {
            D_00202C98 -= step;
wrap_angle:
            if (D_00202C98 < -pi)
                D_00202C98 = pi - (-pi - D_00202C98);
            else if (D_00202C98 > pi)
                D_00202C98 = (D_00202C98 - pi) + -pi;
            goto refresh;
        }

        if (!(pressed & 0x4000)) {
            func_0B96A8(D_0032C118, pressed);
            goto refresh;
        }

        selected = func_0BA408(D_0032C118);
        row = &D_00214210[selected->row];
        balance = func_0284F0();
        if (func_0274B0(0x9a, row->flag)) {
            func_027480(0x9b, row->flag, 0xff);
            func_0CD4F8();
            func_0B6020(11);
        } else if (balance < row->price) {
            func_0B6020(12);
        } else {
            D_00202C54 = 1;
            func_0BA408(D_0032C118);
        }
        format = func_1324B0(0x1f7);
        sprintf(D_0032C1C0, format, func_1324B0(selected->text));
        goto refresh;
    }

    if (state == 1) {
        first = func_1324B0(0x30a);
        second = func_1324B0(0x219);
        func_0D6F50(3, D_0032C1C0, first, second);
        answer = func_0D6A58();
        if (answer == 1) {
            selected = func_0BA408(D_0032C118);
            row = &D_00214210[selected->row];
            func_0284F0();
            func_028510(row->price);
            func_0274D0(0x9a, 1, row->flag);
            func_0CD4F8();
            func_0B6020(1);
            D_00202C54 = 0;
        } else if (answer == 2) {
            func_0B6020(7);
            D_00202C54 = 0;
        }
    }
refresh:
    func_0CDE58();
}
