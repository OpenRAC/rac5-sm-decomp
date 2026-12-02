/* USA LEVEL_16.REL:0x121BF8, 544 bytes.
 * Pinned cc1 and GNU EE as reproduce all five bodies with local call and
 * data controls. Without those controls, the first nonrepresentative
 * placement differs at +0x0. The five callers' explicit pad arguments
 * reproduce their accepted objects. Reopen integration with the reviewed
 * caller corrections and placement bindings.
 */

typedef struct {
    unsigned char unknown_00[8];
    int selection;
    unsigned char unknown_0C[0x10];
    int color;
} Menu;

extern Menu D_001BC4D8;
extern int D_001BC090[3];
extern int D_001BC580;
extern char D_001AAAB0[];
extern int func_0A1420(char *color);
extern int func_0A50B0(int sound);
struct Obj;
extern int func_0A86F8(struct Obj *menu, int buttons);
extern int func_0ABF08(int screen);

void func_121BF8(unsigned int buttons)
{
    if (D_001BC580)
        return;

    if (buttons & 0x8000) {
        func_0ABF08(0x32);
        return;
    }

    if (buttons & 0x4000) {
        if (D_001BC4D8.selection == 3) {
            func_0A50B0(1);
            func_0A50B0(6);
            func_0ABF08(0x2E);
        }
    } else if (buttons & 0x20) {
        int selection = D_001BC4D8.selection;
        if (selection != 1) {
            if (selection != 0) {
                if (selection == 2) {
                    func_0A50B0(0xB);
                    if (D_001BC090[0] == 1)
                        D_001BC090[0] = 0;
                    else
                        D_001BC090[0] = (unsigned int)D_001BC090[0] + 1u;
                }
            } else {
                func_0A50B0(0xB);
                if (D_001BC090[1] == 2)
                    D_001BC090[1] = 0;
                else
                    D_001BC090[1] = (unsigned int)D_001BC090[1] + 1u;
            }
        } else {
            func_0A50B0(0xB);
            if (D_001BC090[2] == 3)
                D_001BC090[2] = 0;
            else
                D_001BC090[2] = (unsigned int)D_001BC090[2] + 1u;
        }
    } else if (buttons & 0x80) {
        int selection = D_001BC4D8.selection;
        if (selection != 1) {
            if (selection != 0) {
                if (selection == 2) {
                    func_0A50B0(0xB);
                    if (D_001BC090[0] == 0)
                        D_001BC090[0] = 1;
                    else
                        D_001BC090[0] = (unsigned int)D_001BC090[0] - 1u;
                }
            } else {
                func_0A50B0(0xB);
                if (D_001BC090[1] == 0)
                    D_001BC090[1] = 2;
                else
                    D_001BC090[1] = (unsigned int)D_001BC090[1] - 1u;
            }
        } else {
            func_0A50B0(0xB);
            if (D_001BC090[2] == 0)
                D_001BC090[2] = 3;
            else
                D_001BC090[2] = (unsigned int)D_001BC090[2] - 1u;
        }
    } else {
        func_0A86F8((struct Obj *)&D_001BC4D8, (int)buttons);
    }

    D_001BC4D8.color = func_0A1420(D_001AAAB0);
}
