/* Find a registered particle system by its descriptor or append a new entry. */
typedef struct {
    unsigned int descriptor[4];
} PAR_System;

typedef struct {
    PAR_System system;
    unsigned char runtime[24];
} PAR_Entry;

typedef struct {
    PAR_Entry entries[32];
    int count;
} PAR_Table;

extern PAR_Table D_01F695E4;
extern int PAR_RegisterSystemSlot_01E7A5D0(const PAR_System *system, int flags);

int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system) {
    PAR_Entry *entry = D_01F695E4.entries;
    PAR_Entry *end = entry + D_01F695E4.count;
    int index;
    for (; entry != end; ++entry) {
        if (system->descriptor[0] == entry->system.descriptor[0] &&
            system->descriptor[1] == entry->system.descriptor[1] &&
            system->descriptor[2] == entry->system.descriptor[2] &&
            system->descriptor[3] == entry->system.descriptor[3]) {
            break;
        }
    }
    index = entry - D_01F695E4.entries;
    if (index == D_01F695E4.count) {
        return PAR_RegisterSystemSlot_01E7A5D0(system, 0);
    }
    return index;
}
