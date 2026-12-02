/* USA LEVEL_16.REL at 0x1635D8. Queries the area and dispatches the eligible class handlers with the forwarded radius.
 * The related LEVEL_01_1971E0.c implementation provides the single-player control.
 * Measured with pinned / gnu-ee-trial and the default compiler flags.
 * Isolated link produces 368 of 388 bytes with 83 differing words. First difference at +0x0.
 * Recover the scan loop and the multiplayer callback convention before another scheduling trial.
 */

typedef struct Item Item;
typedef struct Owner Owner;
typedef int (*Handler)(Item *item, int a, int b, void *pos, void *dir,
                       Owner *owner, float scale);

typedef struct {
    unsigned char pad[0x20];
    Handler handler;
} Class;

typedef struct {
    char *first;
} Link;

struct Item {
    unsigned char pad[0x40];
    Class *type;
    unsigned char pad44[0x14];
    Link *link;
};

struct Owner {
    unsigned char pad[0x30];
    float pos[3];
    unsigned char pad3c[0x1C];
    Link *link;
};

typedef struct {
    int mode;
    float scale;
    int a;
    int b;
} Request;

typedef struct {
    unsigned char pad[0x530];
    Request request;
} Requests;

extern Requests D_001CDC28;
extern float D_001E0630;
extern unsigned int func_01AA58(Item **out, int cap, float *pos, int a, int b, int c, int d, float radius);
extern float func_15B250(Item *item);
extern int func_015538(char *item);
extern int func_0383B8(char *first, Owner *owner);
extern int func_015458(char *first, int kind, char *item, int result);
extern void func_18CD48(Owner *owner, Item *item, int a, int b);

void func_1635D8(Owner *owner, float duration)
{
    Item *items[32];
    Item **next = items;
    unsigned int i = 0;
    unsigned int count = func_01AA58(items, 32, owner->pos, 0x129, 0x101, 2, 1, duration);

    while (i < count) {
        Item *item = *next;
        if (func_15B250(item) != -1.0f) {
            if (!func_015538((char *)item) || func_0383B8(item->link->first, owner)) {
                int result = -1;
                Handler handler = item->type->handler;
                if (handler) {
                    Request *request = &D_001CDC28.request;
                    float scale = request->scale;
                    if (request->mode > 0 && request->mode < 3)
                        scale = D_001E0630 * scale;
                    result = handler(item, request->a, request->b, 0, 0, owner, scale);
                }
                func_015458(owner->link->first, 0xD, (char *)item, result);
                if (result)
                    func_18CD48(owner, item, 1, 0);
            }
        }
        ++i;
        ++next;
    }
}
