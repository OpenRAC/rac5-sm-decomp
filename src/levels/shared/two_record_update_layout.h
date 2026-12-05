typedef struct Rec {
    char pad00[0x30];
    signed char mode;
    char pad31[0x68 - 0x31];
} Rec;

typedef struct State {
    Rec recs[2];
    unsigned char active;
    char pad139[3];
    int value;
} State;

typedef struct Entry {
    char pad[0x44];
} Entry;

extern State RECORD_UPDATE_STATE;
extern Entry RECORD_UPDATE_ENTRIES[];
extern char RECORD_UPDATE_TEMPLATE[];

extern void UPDATE_BOUND_RECORD(char *record, void *moby);
extern void UPDATE_RECORD(char *record);
extern void FINISH_RECORD(char *record);
extern void CONFIGURE_RECORD(char *record, Entry *entry, int value, char *table, int count);
static __inline__ unsigned char IsMode3(Rec *r)
{
    return r->mode == 3;
}
