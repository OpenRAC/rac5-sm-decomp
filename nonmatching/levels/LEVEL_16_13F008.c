/* USA multiplayer CrateWeapon initializer, LEVEL_16.REL 0x13F008.
 *
 * Pinned GNU EE -O2 -G0 with gnu-ee-trial as links 340 bytes with two
 * differing words from +0x70. The extended request prepares the object
 * key and the player address in the opposite order. Reopen with a
 * source form that changes that schedule while keeping both measured
 * aggregate copies and the three- and four-entry exclusion lists.
 */

typedef struct {
    char pad00[0x10];
    unsigned char b10;
    unsigned char b11;
    unsigned char pad12;
    unsigned char b13;
    unsigned char b14;
    unsigned char b15;
} Src;

typedef struct {
    int used[4];
} Req4;

typedef struct {
    int used[3];
} Req3;

typedef struct {
    char pad00[0x54];
    Src *src;
    int *out;
    char pad5C[0x70 - 0x5C];
    int w70;
} Obj;

extern unsigned char D_001BD79C;
extern int D_001D04A0;
struct Player;
extern struct Player D_001E4090;
extern int func_112A88(int a0, int a1, int a2);
extern int func_13F480(int object_key, struct Player *player, int *used, unsigned int count);
extern void func_15D4E8(int key, float f);
extern void func_183128(Obj *o, void *link);

int func_13F008(Obj *o)
{
    Src *s = o->src;
    int *out = o->out;
    union {
        Req4 extended;
        Req3 basic;
    } request;
    int ok;

    *out = 0;
    if (func_112A88(s->b13, s->b14, s->b15) != 0)
        return -1;
    D_001BD79C = 1;
    if (D_001D04A0 == 0x13) {
        request.extended = (Req4){ { 2, s->b10, s->b11, 12 } };
        ok = func_13F480((int)o, &D_001E4090, request.extended.used, 4);
    } else {
        request.basic = (Req3){ { 2, s->b10, s->b11 } };
        ok = func_13F480((int)o, &D_001E4090, request.basic.used, 3);
    }
    D_001BD79C = 0;
    if (ok == 0)
        return -1;
    func_15D4E8((int)o, 30.0f);
    func_183128(o, out + 1);
    o->w70 = 0;
    return 1;
}
