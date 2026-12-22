/* RAC5 role
 * Symbol: func_1080D8
 * Name: ResolveRecordAssets
 * Kind: descriptive
 * Subsystem: Asset loader / WAD
 * Confidence: medium
 * Behavior: Looks up the record's id in the table D_001D1710 and stops when
 *   it is missing or when the revision or the name hash differs. Otherwise
 *   copies four words into the record and, for each of its 52-byte asset
 *   slots, finds the slot's name table and replaces the stored signatures by
 *   loaded models, animations and links. A slot whose assets are missing has
 *   its first field, and usually its second, set to zero.
 * Evidence: func_107988 and func_1073A0 find assets by signature and type,
 *   func_109408 prepares a model header, func_107FD8 relocates link tables and
 *   func_107A70 converts a handle. One record id, 0xC7358C6B, takes its model
 *   from func_02D290 instead; what that record is, is unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1080D8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x1080D8 */
typedef struct {
    int pad_00;
    unsigned int first_04;
    unsigned int second_08;
    unsigned int links_0C;
    unsigned int pad_10;
    unsigned int extra_14;
    unsigned int extra_18;
    void *names_1C;
    unsigned int key_20;
    char pad_24[0xC];
    unsigned char count_30;
    unsigned char bank_31;
    char pad_32[2];
} Asset;

typedef struct {
    int pad_00;
    unsigned int words_04[4];
    char *name_14;
    unsigned int revision_18;
} World;

typedef struct {
    unsigned int id_00;
    World *world_04;
} Entry;

typedef struct {
    int pad_00;
    Asset *assets_04;
    char pad_08[8];
    World *world_10;
    unsigned int words_14[4];
    unsigned int id_24;
    unsigned int hash_28;
    unsigned int revision_2C;
    char pad_30[0xC];
    unsigned char count_3C;
} Request;

typedef struct {
    unsigned char pad_00[4];
    unsigned char count_04;
    unsigned char pad_05[3];
    unsigned int names_08[1];
} Names;

typedef struct {
    char pad_00[0x7C];
    void *context_7C;
    char pad_80[0x40];
    Names names_C0;
} File;

extern Entry D_001D1710[];
extern unsigned int D_001D1998;
extern void *G_TransitionWadCompacted;

extern unsigned int func_0F05E0(char *name);
extern void *func_107988(unsigned int signature, int type);
extern void *GetBufferCachePtr(void) __asm__("GetBufferCachePtr__Fv");
extern void *func_1073A0(unsigned int signature, int type, void *header);
extern void func_107830(void *first, void *second);
extern void func_107808(void *table, void *context);
extern int GLOBALWAD_GetTransitionBankIndex(void *header) __asm__("GLOBALWAD_GetTransitionBankIndex__FP15WAD_FILE_HEADER");
extern int func_02D290(unsigned int id);
extern int func_109018(void *file, unsigned int *out);
extern unsigned int func_109408(void *file);
extern unsigned int func_1086D0(void *file, int mode);
extern unsigned int func_0771F8(unsigned int index);
extern unsigned int func_108D80(void *file);
extern int func_107FD8(Asset *asset, void *file);
extern unsigned int func_107A70(unsigned int handle, int mode);

static __inline__ void Clear(Asset *a)
{
    a->first_04 = 0;
    a->second_08 = 0;
}

void func_1080D8(Request *r, void *header)
{
    Entry *e = D_001D1710;
    Entry *end = e + D_001D1998;
    World *w;
    Asset *a;
    Asset *last;
    char *base;
    void *cache;
    void *file;
    File *found;
    unsigned int key;
    unsigned int index;

    while (1) {
        if (e >= end) {
            return;
        }
        if (e->id_00 == r->id_24) {
            break;
        }
        e++;
    }
    w = e->world_04;
    r->world_10 = w;
    if (r->revision_2C != w->revision_18) {
        return;
    }
    if (w->name_14 != 0) {
        if (r->hash_28 != func_0F05E0(w->name_14)) {
            return;
        }
    }
    r->words_14[0] = w->words_04[0];
    r->words_14[1] = w->words_04[1];
    r->words_14[2] = w->words_04[2];
    r->words_14[3] = w->words_04[3];
    a = r->assets_04;
    last = a + r->count_3C;
    for (; a < last; a++) {
        key = a->key_20 ^ 0xAABBCCDD;
        base = func_107988(key, 4);
        cache = GetBufferCachePtr();
        if (cache == 0) {
            return;
        }
        if (base != 0) {
            found = func_1073A0(key + 1, 4, cache);
            base += 0xC0;
            if (found != 0) {
                func_107830(base, &found->names_C0);
                a->count_30 = ((Names *)base)->count_04;
                a->names_1C = ((Names *)base)->names_08;
                a->bank_31 = 0xFF;
            } else {
                found = func_1073A0(key + 1, 4, G_TransitionWadCompacted);
                if (found != 0) {
                    func_107808(base, found->context_7C);
                    a->count_30 = ((Names *)base)->count_04;
                    a->names_1C = ((Names *)base)->names_08;
                    a->bank_31 = GLOBALWAD_GetTransitionBankIndex(found);
                }
            }
        } else {
            a->count_30 = 0;
            a->names_1C = 0;
        }
        if (a->second_08 != 0) {
            if (r->id_24 == 0xC7358C6B) {
                a->first_04 = func_02D290(a->first_04);
                if (a->first_04 == 0) {
                    Clear(a);
                    continue;
                }
            } else {
                file = func_107988(a->first_04, 5);
                if (file == 0 || func_109018(file, &a->first_04) == 0) {
                    Clear(a);
                    continue;
                }
            }
            file = func_107988(a->second_08, 5);
            if (file == 0) {
                Clear(a);
                continue;
            }
            a->second_08 = func_109408(file);
            if (a->second_08 == 0) {
                a->first_04 = 0;
                continue;
            }
        } else {
            index = func_1086D0(func_107988(a->first_04, 5), 0);
            if (index == 0xFFFFFFFF) {
                a->first_04 = 0;
                continue;
            }
            a->first_04 = func_0771F8(index);
            if (a->first_04 == 0) {
                continue;
            }
        }
        if (a->extra_14 != 0) {
            file = func_107988(a->extra_14, 5);
            if (file == 0) {
                Clear(a);
                continue;
            }
            a->extra_14 = func_108D80(file);
            if (a->extra_14 == 0) {
                Clear(a);
                continue;
            }
        }
        if (a->links_0C != 0) {
            file = func_107988(a->links_0C, 5);
            if (file == 0 || func_107FD8(a, file) == 0) {
                Clear(a);
                continue;
            }
        }
        a->extra_18 = func_107A70(a->extra_18, 5);
    }
}
