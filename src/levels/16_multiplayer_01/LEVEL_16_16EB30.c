/* RAC5 role
 * Symbol: func_16EB30
 * Name: HandleWeaponPowerupPickup
 * Kind: descriptive
 * Subsystem: Powerups / Weapon ammo
 * Confidence: medium
 * Behavior: Acts only when the owner stored in the object state is the owner
 *   in the message. With flag 1 it formats the weapon name into the shared
 *   text buffer, shows it on the screen of the player and removes the object.
 *   With flag 2 it adds the ammo pack of the current weapon level to the ammo
 *   count, limited to the maximum, updates the ammo display of the player,
 *   shows a singular or plural text with the rounds gained and removes the
 *   object.
 * Evidence: func_0220C8 returns the ammo record for a weapon and a player
 *   column, func_10F330 looks up localized strings, sprintf fills D_002E5988
 *   and func_0A7FD0 displays it. The second argument passed to func_06F940 has
 *   no known meaning there.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x16EB30; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x16EB30 */
typedef struct Item {
    char pad_00[0x10];
    int name;
    char pad_14[0x14];
    int gainOne;
    int gainMany;
    char pad_30[8];
    unsigned int max;
    unsigned int pack;
} Item;

typedef struct Ammo {
    char pad_00[0x10];
    Item *items[11];
    int level;
    unsigned int count;
} Ammo;

typedef struct Owner {
    char pad_00[0xF4];
    int player;
    int column;
} Owner;

typedef struct State {
    Owner *owner;
    int weapon;
    char pad_08[0x14];
    unsigned int flags;
} State;

typedef struct Obj {
    char pad_00[0x58];
    State *state;
} Obj;

typedef struct Msg {
    Owner *owner;
    char pad_04[4];
    int screen;
} Msg;

typedef struct Count {
    unsigned int v;
} Count;

extern char D_002E5988[];

extern int sprintf(char *buf, const char *fmt, ...);
extern int func_022110(unsigned int a0, int a1);
extern Ammo *func_0220C8(unsigned int row, int column);
extern char *func_10F330(int key);
extern void func_10F180(unsigned char *text, unsigned int count);
extern void func_0A7F28(void);
extern void func_0A7FD0(int index, char *name, int flag, int value);
extern void func_0A62C0(unsigned int index, unsigned int value);
extern void func_0A61C8(int index, int value);
extern void func_06F940(Obj *o);

static __inline__ unsigned int *MinRef(unsigned int *a, unsigned int *b)
{
    return *b < *a ? b : a;
}

static __inline__ void Announce(Msg *m)
{
    func_0A7F28();
    func_0A7FD0(m->screen, D_002E5988, 0, 0x5A);
}

void func_16EB30(Obj *o, Msg *m)
{
    State *st;
    Item *item;
    Ammo *ammo;
    Owner *owner;
    Count sum;
    unsigned int old;
    unsigned int total;
    unsigned int gain;

    st = o->state;
    if (st->flags & 1) {
        if (st->owner == m->owner) {
            item = (Item *)func_022110(st->weapon, -1);
            sprintf(D_002E5988, func_10F330(0x238), func_10F330(item->name));
            Announce(m);
            ((void (*)(Obj *, int))func_06F940)(o, 1);
        }
    }
    if (st->flags & 2) {
        owner = st->owner;
        if (owner == m->owner) {
            ammo = func_0220C8(st->weapon, owner->column);
            old = ammo->count;
            sum.v = old + ammo->items[ammo->level]->pack;
            total = *MinRef(&sum.v, &ammo->items[ammo->level]->max);
            ammo->count = total;
            gain = total - old;
            func_0A62C0(owner->player - 1, total);
            func_0A61C8(owner->player - 1, 0x5A);
            if (gain == 1) {
                sprintf(D_002E5988, func_10F330(ammo->items[ammo->level]->gainOne), 1);
                func_10F180((unsigned char *)D_002E5988, 0x40);
            } else {
                sprintf(D_002E5988, func_10F330(ammo->items[ammo->level]->gainMany), gain);
                func_10F180((unsigned char *)D_002E5988, 0x40);
            }
            Announce(m);
            ((void (*)(Obj *, int))func_06F940)(o, 1);
        }
    }
}
