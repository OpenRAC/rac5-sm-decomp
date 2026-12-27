/* RAC5 role
 * Symbol: func_1C5A08
 * Name: CheckDreamtimeTriggers
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Requests entry 5865 when the counter reaches its target or the camera point
 *   enters two volumes in order. Marks each completed check separately.
 * Evidence: func_0BAFC8 forwards the entry to a name lookup. The two calls to func_027830
 *   use the same ID 122 with different final flags.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1C6F10
 */
typedef struct Handles {
    void *h[2];
    unsigned int count;
} Handles;

typedef struct Obj {
    char pad00[0x54];
    Handles *f54;
} Obj;

typedef struct Rec {
    char pad00[8];
    unsigned char b08;
    char pad09[3];
    unsigned char b0C;
    unsigned char b0D;
} Rec;

typedef struct Cam {
    char pad00[0x59C];
    char *f59C;
} Cam;

extern Rec D_00246830;
extern Cam D_0024AA40;
extern char D_0023DAA8[];

struct TriggerVolume;
extern int func_086800(const struct TriggerVolume *volume, const float *point);
extern void func_0BAFC8(void *first, void *second);
extern void func_027830(int index, unsigned char value, unsigned char bit);

void func_1C5A08(Obj *o)
{
    Handles *h;
    Cam *cam;

    cam = &D_0024AA40;
    h = o->f54;
    if (D_00246830.b0C == 1) {
        if (!(D_00246830.b08 < h->count)) {
            func_0BAFC8(D_0023DAA8, (void *)0x16E9);
            func_027830(0x7A, 0xFF, 0);
            D_00246830.b0C = 0x40;
        }
    }
    switch (D_00246830.b0D) {
    case 0:
        break;
    case 1:
        if (func_086800((const struct TriggerVolume *)(h->h[0]), (const float *)(cam->f59C + 0x30)) != 0) {
            D_00246830.b0D = 2;
        }
        break;
    case 2:
        if (func_086800((const struct TriggerVolume *)(h->h[1]), (const float *)(cam->f59C + 0x30)) != 0) {
            func_0BAFC8(D_0023DAA8, (void *)0x16E9);
            func_027830(0x7A, 0xFF, 1);
            D_00246830.b0D = 0x40;
        }
        break;
    case 0x40:
        break;
    case 0x80:
        break;
    }
}
