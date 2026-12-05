typedef struct GDE_Sound GDE_Sound;

typedef struct {
    char pad_00[0x14];
    unsigned short count;
} Link;

typedef union {
    unsigned int offset;
    Link *link;
} LinkRef;

typedef struct {
    LinkRef ref;
    char pad_04[0x0C];
    float timer;
    char pad_14[4];
    float radius;
    char pad_1C;
    unsigned char hot;
    unsigned char age;
    unsigned char restrict_slot[3];
} Rec;

typedef struct {
    int w00;
    char pad_04[10];
    unsigned char b0E;
    unsigned char b0F;
    int w10;
    int w14;
    float f18;
} Sub;

typedef struct {
    char pad_00[0x30];
    char pos[0x14];
    char pad_44[2];
    unsigned char b46;
    char pad_47[0x0D];
    Rec *rec;
    Sub *sub;
    char pad_5C[0x10];
    unsigned int color;
    char pad_70[6];
    unsigned char b76;
    unsigned char b77;
} Obj;

typedef struct Pool Pool;

extern GDE_Sound *HOOKSHOT_SOUND;
extern unsigned char *HOOKSHOT_LINK_BASE;
extern Pool HOOKSHOT_OBJECT_POOL;
extern GDE_Sound *GET_HOOKSHOT_SOUND(unsigned int signature);
extern int HOOKSHOT_SLOT_DISABLED(int a, int b, int c);
extern void REGISTER_HOOKSHOT(Pool *pool, Sub *sub, char *a, char *b, unsigned int flags);

static __inline__ int Rebase(LinkRef *ref)
{
    int ok;

    if (ref->offset == 0) {
        ok = 0;
    } else {
        ref->link = (Link *)(HOOKSHOT_LINK_BASE + ref->offset);
        ok = 1;
    }
    return ok;
}
