/* RAC5 role
 * Symbol: func_0EBDF8
 * Name: BOG_Open
 * Kind: descriptive
 * Subsystem: Shared / BOG file
 * Confidence: high
 * Behavior: Checks the four-byte magic at D_00174A78 and version 0x3C of a
 *   level geometry block. A block with a size field under 0x75 is accepted
 *   without further work. Otherwise it frees the old level record, allocates
 *   and clears a new one, copies the colour and the counts of the twelve
 *   lists, and turns the list offsets and the offsets inside their entries
 *   into addresses relative to the block. Returns 1 on success and 0 on a
 *   wrong header or a failed allocation.
 * Evidence: The magic bytes are BOG and a space, and the allocation passes
 *   the source path string SHARED/BOG/bogFile.cpp at D_00174A80 with line 100.
 *   The descriptive name follows that file name; the original function name is
 *   not known. The two further integer arguments are set to 0 by the loader
 *   and are not read.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0EBDF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0EBDF8 */
typedef unsigned int u32;

typedef struct List {
    u32 data;
    u32 count;
} List;

typedef struct Header {
    char magic[4];
    u32 version;
    u32 size;
    u32 pad0C;
    u32 color;
    List lists[12];
} Header;

typedef struct Level {
    u32 color;
    List lists[12];
    char pad64[0xC];
} Level;

typedef struct Item {
    char pad00[0x10];
    u32 data;
    int pad14;
} Item;

typedef struct Part {
    int pad00;
    u32 a;
    u32 b;
    u32 c;
    char pad10[0x34];
} Part;

typedef struct Track {
    char pad00[0x40];
    u32 keys;
    char pad44[0x10];
    u32 extra;
    char pad58[0x28];
} Track;

typedef struct Clip {
    char pad00[0xC];
    u32 data;
} Clip;

typedef struct Link {
    int pad00;
    u32 a;
    u32 b;
    char pad0C[0xC];
} Link;

extern char D_00174A78[];
extern char D_00174A80[];
extern Level *D_00165D70[1];
extern u32 D_00165D74[1];

extern int memcmp(const void *a, const void *b, unsigned int n);
extern void *memset(void *dst, int value, unsigned int n);
extern void free(void *p);
extern void *func_0EB508(int size, int zero, char *file, int line);

int func_0EBDF8(Header *h, int b, int c)
{
    u32 i;
    u32 j;
    u32 k;
    u32 l;
    u32 m;
    u32 n;
    int ret;
    Item *item;
    Part *part;
    Track *track;
    Clip *clip;
    Link *link;

    ret = 0;
    if (memcmp(h->magic, D_00174A78, 4))
        goto end;
    if (h->version != 0x3C)
        goto end;
    if (h->size < 0x75) {
        ret = 1;
        goto end;
    }
    D_00165D74[0] = (u32)h;
    if (D_00165D70[0])
        free(D_00165D70[0]);
    D_00165D70[0] = func_0EB508(sizeof(Level), 0xF, D_00174A80, 0x64);
    if (!D_00165D70[0])
        goto end;
    memset(D_00165D70[0], 0, sizeof(Level));
    D_00165D70[0]->color = h->color | 0xFF000000;
    D_00165D70[0]->lists[0].count = h->lists[0].count;
    if (h->lists[0].count)
        D_00165D70[0]->lists[0].data = D_00165D74[0] + h->lists[0].data;
    D_00165D70[0]->lists[1].count = h->lists[1].count;
    if (h->lists[1].count)
        D_00165D70[0]->lists[1].data = D_00165D74[0] + h->lists[1].data;
    D_00165D70[0]->lists[2].count = h->lists[10].count;
    D_00165D70[0]->lists[3].count = h->lists[11].count;
    if (h->lists[10].count) {
        D_00165D70[0]->lists[2].data = D_00165D74[0] + h->lists[10].data;
        D_00165D70[0]->lists[3].data = D_00165D74[0] + h->lists[11].data;
        for (i = 0; i < D_00165D70[0]->lists[2].count; i++) {
            item = &((Item *)D_00165D70[0]->lists[2].data)[i];
            if (item->data)
                item->data = D_00165D74[0] + item->data;
        }
    }
    if (h->lists[8].count) {
        D_00165D70[0]->lists[4].data = D_00165D74[0] + h->lists[8].data;
        D_00165D70[0]->lists[5].data = D_00165D74[0] + h->lists[9].data;
        D_00165D70[0]->lists[4].count = h->lists[8].count;
        D_00165D70[0]->lists[5].count = h->lists[9].count;
        for (j = 0; j < D_00165D70[0]->lists[4].count; j++) {
            item = &((Item *)D_00165D70[0]->lists[4].data)[j];
            if (item->data)
                item->data = D_00165D74[0] + item->data;
        }
    }
    D_00165D70[0]->lists[7].count = h->lists[2].count;
    D_00165D70[0]->lists[6].count = h->lists[3].count;
    D_00165D70[0]->lists[8].count = h->lists[4].count;
    if (h->lists[4].count) {
        D_00165D70[0]->lists[7].data = h->lists[2].count ? D_00165D74[0] + h->lists[2].data : 0;
        D_00165D70[0]->lists[6].data = D_00165D74[0] + h->lists[3].data;
        D_00165D70[0]->lists[8].data = D_00165D74[0] + h->lists[4].data;
        for (k = 0; k < D_00165D70[0]->lists[6].count; k++) {
            part = &((Part *)D_00165D70[0]->lists[6].data)[k];
            if (part->a)
                part->a = D_00165D74[0] + part->a;
            if (part->b)
                part->b = D_00165D74[0] + part->b;
            if (part->c)
                part->c = D_00165D74[0] + part->c;
        }
        for (l = 0; l < D_00165D70[0]->lists[8].count; l++) {
            track = &((Track *)D_00165D70[0]->lists[8].data)[l];
            track->keys = D_00165D74[0] + track->keys;
            if (track->extra)
                track->extra = D_00165D74[0] + track->extra;
        }
    }
    D_00165D70[0]->lists[9].count = h->lists[5].count;
    if (h->lists[5].count)
        D_00165D70[0]->lists[9].data = D_00165D74[0] + h->lists[5].data;
    D_00165D70[0]->lists[10].count = h->lists[6].count;
    D_00165D70[0]->lists[11].count = h->lists[7].count;
    if (h->lists[7].count) {
        D_00165D70[0]->lists[10].data = D_00165D74[0] + h->lists[6].data;
        D_00165D70[0]->lists[11].data = D_00165D74[0] + h->lists[7].data;
        for (m = 0; m < D_00165D70[0]->lists[10].count; m++) {
            clip = &((Clip *)D_00165D70[0]->lists[10].data)[m];
            if (clip->data)
                clip->data = D_00165D74[0] + clip->data;
        }
        for (n = 0; n < D_00165D70[0]->lists[11].count; n++) {
            link = &((Link *)D_00165D70[0]->lists[11].data)[n];
            link->a = D_00165D74[0] + link->a;
            if (link->b)
                link->b = D_00165D74[0] + link->b;
        }
    }
    ret = 1;
end:
    return ret;
}
