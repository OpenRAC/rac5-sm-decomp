/* LEVEL_04:0x195C98 -- watches the object's event flags: counts up while the first slot is in state 7 and raises the event after 600 frames, and re-raises two events for every listed entry of the matching kind. */
typedef struct {
    char pad0[0x45];
    unsigned char state;
} Slot;

typedef struct {
    char pad0[0x44];
    unsigned char count;
} Table;

typedef struct {
    char pad0[0xE4];
    int wE4;
} Part;

typedef struct {
    char pad0[0x24];
    unsigned int kind;
} Type;

typedef struct {
    char pad0[0x40];
    Type *type;
    char pad44[0x58 - 0x44];
    Part *part;
} Entry;

typedef struct {
    Entry *entry;
    int pad4;
} Pair;

typedef struct {
    char pad0[0x58];
    Pair *pairs;
} Holder;

typedef struct {
    char pad0[0x20];
    Holder *holder;
} Info;

typedef struct Obj Obj;
struct Obj {
    char pad0[0x54];
    Info *info;
    char pad58[0x70 - 0x58];
    float timer;
};

typedef struct {
    char pad0[0x54];
    Info *info;
} Root;

extern Slot *D_00221E2C;
extern char D_0023CA88[];
extern char D_0023CAA0[];
extern char D_0023CAB8[];

extern int func_0B8C50(int id);
extern int func_08B220(int n);
extern int func_0B9390(int id);
extern void func_0B9328(char *tab, int id, unsigned int v);
extern int func_176790(Entry *e);

void func_195C98(Obj *o)
{
    Slot **first;
    Root *root;
    Holder *h;
    Entry *e;
    int i;
    int n;
    Pair *p;

    first = (Slot **)o->info;
    if (func_0B8C50(-0x54) == 0) {
        if ((*first)->state == 7) {
            if ((func_08B220(0x10) & 0xE000) != 0) {
                func_0B9390(-0x54);
            } else {
                o->timer = o->timer + 1.0f;
                if (600.0f <= o->timer) {
                    func_0B9328(D_0023CA88, -0x54, 0xFFFFFFFFu);
                }
            }
        }
    }
    root = (Root *)D_00221E2C;
    if (root == 0) {
        return;
    }
    if (func_0B8C50(-0x75) == 0 || func_0B8C50(-0x76) == 0) {
        h = root->info->holder;
        n = ((Table *)h->pairs)->count;
        for (i = 0; i < n; i++) {
            p = h->pairs + i;
            e = p->entry;
            if (e->type->kind == 0xDAC6B9D8) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 15 of 114 words differ */
                    if (func_0B8C50(-0x75) == 0 && func_176790(e) != 0) {
                        func_0B9328(D_0023CAA0, -0x75, 0xFFFFFFFFu);
                    }
                } while (0);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 4 of 114 words differ */
                    if (func_0B8C50(-0x76) == 0 && e->part->wE4 != 0) {
                        func_0B9328(D_0023CAB8, -0x76, 0xFFFFFFFFu);
                    }
                } while (0);
            }
        }
    }
}

/* RAC5 role
 * Symbol: func_195C98
 * Name: UpdateLevel04HelpManager
 * Kind: descriptive
 * Subsystem: User interface / Help messages
 * Confidence: high
 * Behavior: Per-frame update of the help object of level 4. While the first
 *   destruction derby is in state 7 it counts frames and after 600 shows
 *   the message about attacking torsos; a press of one of three face
 *   buttons marks the message as shown instead. While a microbot toss
 *   exists, it looks through the vehicles of its controller and, for an
 *   EnemyBotFlingerVehicle, shows the message about punching when the byte
 *   at 0x46 of the vehicle is 1 and the one about blocking when a word of
 *   its state is set. Each message comes once.
 * Evidence: The class table names this callback Level04HelpManager::update,
 *   and the class names its placement variable firstDestructionDerby. The
 *   strings are hd75_attack_torsos, ht_botflinger_punch and
 *   ht_botflinger_block. Only MicrobotToss::update writes D_00221E2C, and
 *   the variable at 0x20 of that class is vehicleController. func_0B8C50
 *   and func_0B9390 read and set the shown mark of a message, and
 *   func_0B9328 shows one with its voice line. State 7 is the running state
 *   of the microbot toss; for the derby this is inferred. The byte at 0x46
 *   and the word at 0xE4 of the state are not identified.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x195C98; one complete USA placement
 */
