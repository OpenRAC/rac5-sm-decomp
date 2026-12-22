/* RAC5 role
 * Symbol: func_138B30
 * Name: UpdateWrench
 * Kind: descriptive
 * Subsystem: Moby / Wrench
 * Confidence: high
 * Behavior: Updates the wrench: resets its swing when the hero changes
 *   state, chooses the trail color and draws the trail of the current swing.
 * Evidence: It is the registered update callback of the class Wrench
 *   (config/levels/class_callbacks.tsv). Its case tables have 60 entries. The
 *   meaning of the single states is read from the called functions only.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x138B30; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x138B30 */
struct Moby;

struct Hero {
    char pad000[0x100];
    short state;
    char pad102[6];
    unsigned short step;
    char pad10A[0x492];
    struct Moby *body;
    char pad5A0[0x30];
    unsigned int weapon;
    char pad5D4[0x38C];
    unsigned long status;
};

struct Data {
    struct Hero *hero;
    char pad04[0xC4];
    short trail;
    unsigned char fieldCA;
    char padCB[2];
    unsigned char fieldCD;
    char padCE[0xE];
    float linger;
    char padE0[0x18];
    unsigned char fieldF8;
    unsigned char fieldF9;
    unsigned char fieldFA;
    char padFB[1];
    unsigned char lastState;
    unsigned char lastStep;
    char padFE[1];
    unsigned char odd;
};

struct Moby {
    char pad00[0x46];
    unsigned char visible;
    char pad47[0x11];
    struct Data *data;
};

extern unsigned char D_00166934;
extern unsigned char D_00166935;
extern void func_106908(short *trail, struct Moby *moby, struct Moby *body, int part, int color);
extern int func_138E50(struct Moby *moby);
extern int func_06F5B8(struct Moby *moby, int flag);
extern int func_06F830(struct Moby *moby);
extern void func_06F718(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_138EB8(struct Moby *moby);

void func_138B30(struct Moby *moby)
{
    struct Data *data = moby->data;
    struct Hero *hero = data->hero;
    int color;

    data->fieldFA = 0;
    if (hero->state != data->lastState || hero->step != data->lastStep) {
        if ((hero->status & 0x80000000000) == 0) {
            if (!((hero->state == 17 && data->lastState == 16) || (hero->state == 18 && data->lastState == 17) || (hero->state == 19 && data->lastState == 18))) {
                data->fieldCA = 0;
                data->fieldCD = 0;
                data->fieldF9 = 0;
                D_00166934 = 0;
                D_00166935 = 0;
                data->fieldF8 = 0;
            }
            data->lastState = hero->state;
            data->lastStep = hero->step;
        }
    }
    data->linger -= 1.0f;
    if (data->linger < 0.0f) {
        data->linger = 0.0f;
    }
    color = 0;
    switch (hero->weapon) {
    case 1:
    case 8:
        color = 1;
        break;
    case 4:
    case 11:
        color = 2;
        break;
    case 3:
    case 9:
        color = 3;
        break;
    case 2:
    case 10:
        color = 4;
        break;
    case 5:
        color = 5;
        break;
    case 6:
    case 12:
        color = 6;
        break;
    case 7:
    case 13:
        color = 7;
        break;
    }
    if (color != 0 || data->odd != 1) {
        switch (hero->state) {
        case 10:
            func_106908(&data->trail, moby, hero->body, 1, color);
            break;
        case 11:
            func_106908(&data->trail, moby, hero->body, 2, color);
            break;
        case 18:
            func_106908(&data->trail, moby, hero->body, 3, color);
            break;
        case 36:
            func_138E50(moby);
            break;
        case 55:
            if (hero->step == 6) {
                func_106908(&data->trail, moby, hero->body, 0, color);
            }
            break;
        case 31:
            if (hero->step == 5) {
                func_106908(&data->trail, moby, hero->body, 0, color);
            }
            break;
        case 9:
            func_106908(&data->trail, moby, hero->body, 0, color);
            break;
        case 17:
        case 22:
            break;
        default:
            if (func_06F5B8(moby, 0) != 0 && func_06F830(moby) != 0) {
                func_06F718(moby, 0, 0.4f, 0, 1, 0.0f);
            }
            break;
        }
    }
    if (moby->visible != 0) {
        func_138EB8(moby);
    }
    data->odd = data->odd == 0;
}
