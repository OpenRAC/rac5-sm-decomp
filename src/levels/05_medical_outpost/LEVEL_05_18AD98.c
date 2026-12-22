/* RAC5 role
 * Symbol: func_18AD98
 * Name: Lvl05Secret::update
 * Kind: inferred
 * Subsystem: Level 05 / Secret area
 * Confidence: high
 * Behavior: Runs the secret area of level 5. In state 0 it sets flag 0x20 on
 *   all parts, counts the time while the player stands inside a volume and
 *   posts a message after 60 seconds. When the button object is used it starts
 *   a screen fade; at the end of the fade the player moves to the position of
 *   the area, the part flags are cleared and state 1 begins. In state 1 it
 *   passes parts with two mesh keys to their own functions, clears 15 slots
 *   and closes the area again when the player is within the square distance 5
 *   of the exit object.
 * Evidence: The class table places this function in the update slot of
 *   Lvl05Secret. D_00220E40 is the hero object with the position at +0x30.
 *   func_082088 tests a point against a volume, func_0A45C0 and func_0A45F8
 *   start and test a fade, and the part list holds up to 72 objects with the
 *   count at +0x120.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x18AD98; one complete USA placement
 */

/* LEVEL_05.REL:0x18AD98 */
typedef struct Mesh {
    char pad_00[0x24];
    int key;
} Mesh;

typedef struct Obj Obj;

typedef struct Links {
    Obj *button;
    Obj *exit;
    void *volume;
    Obj *door;
} Links;

typedef struct Parts {
    Obj *part[72];
    unsigned int count;
} Parts;

struct Obj {
    char pad_00[0x20];
    float rot[4];
    float pos[4];
    Mesh *mesh;
    unsigned char b44;
    unsigned char state;
    unsigned char step;
    char pad_47[0xD];
    Links *links;
    Parts *parts;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float timer;
};

extern Obj D_00220E40;

static __inline__ Obj *Hero(void)
{
    return &D_00220E40;
}

extern unsigned char D_001F78D4;
extern int D_002115B8[];

extern void func_079CF8(Obj *o, int state);
extern int func_082088(const void *volume, const float *point);
extern int func_0B21F8(int *msg, int code, unsigned int value);
extern unsigned int func_0857A0(void);
extern void func_0A45C0(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0A45F8(int index);
extern void func_037E10(float *rot, void *camera);
extern void func_153090(Obj *part);
extern void func_154930(Obj *part);
extern void func_017980(int slot, int value);

static __inline__ void Copy3(float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ float DistSq2(const Obj *a, const Obj *b)
{
    float dx = a->pos[0] - b->pos[0];
    float dz = a->pos[2] - b->pos[2];

    return dx * dx + dz * dz;
}

static __inline__ void ClearSlots(void)
{
    unsigned int i;

    for (i = 0; i < 15; i++) {
        func_017980((unsigned char)i, 0);
    }
}

void func_18AD98(Obj *o)
{
    Links *links;
    Parts *parts;

    links = o->links;
    parts = o->parts;
    if (o->state == 0) {
        if (o->step == 0) {
            unsigned int i;

            for (i = 0; i < parts->count; i++) {
                parts->part[i]->flags |= 0x20;
            }
            o->step = 1;
        }
        if (o->step == 1) {
            if (links->door->state != 0) {
                func_079CF8(o, 1);
            }
            if (func_082088(links->volume, Hero()->pos)) {
                o->timer += 0.033333335f;
            }
            if (o->timer >= 60.0f) {
                func_0B21F8(D_002115B8, -0x6C, 0xFFFFFFFF);
                o->step = 2;
            }
        }
        if ((links->button->flags & 0x200000) != 0 && func_0857A0() != 0) {
            links->door->flags |= 0x10;
        }
        if ((links->button->flags & 1) == 0) {
            func_0A45C0(0, 0xFFFFFFFF, 0x20, 0x20, 3, 0);
            if (func_0A45F8(0) != 0) {
                unsigned int i;

                Copy3(Hero()->pos, o->pos);
                func_037E10(o->rot, 0);
                D_001F78D4 = 1;
                o->step = 0;
                for (i = 0; i < parts->count; i++) {
                    parts->part[i]->flags &= ~0x20;
                    parts->part[i]->flags &= ~0x10;
                }
                o->state = 1;
            }
        }
    } else if (o->state == 1) {
        if (o->step == 0) {
            unsigned int i;

            for (i = 0; i < parts->count; i++) {
                if (parts->part[i]->mesh->key == 0x114CD815) {
                    func_153090(parts->part[i]);
                } else if (parts->part[i]->mesh->key == 0x4109ABC7) {
                    func_154930(parts->part[i]);
                }
            }
            o->step = 1;
        }
        ClearSlots();
        if (DistSq2(links->exit, Hero()) < 5.0f) {
            links->door->flags &= ~0x10;
            func_079CF8(o, 1);
        }
    }
}
