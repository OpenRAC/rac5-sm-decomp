/*
 * LEVEL_05.REL [0x1AA6A0, 0x1AA834).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 380 of 404 bytes with 99 differing words. First difference
 * +0x4.
 * Reopen on the state decision tree and reload of the progress record after the first
 * switch. Review the accepted notification wrapper's pointer declaration against its
 * integer message ID.
 */
typedef struct {
    unsigned char reserved_00[0x44];
    unsigned int state_word;
} GateStatus;

typedef struct {
    unsigned char reserved_00[0x45];
    unsigned char state;
} Actor;

typedef struct {
    GateStatus *control;
    Actor *first;
    Actor *second;
} Links;

typedef struct {
    unsigned char reserved_00[0x54];
    Links *links;
} SkillPointActor;

typedef struct {
    unsigned int start_time;
    unsigned char second_latch;
    unsigned char reserved_05[7];
    unsigned char second_state;
    unsigned char first_state;
} Progress;

extern Progress D_0021CC30;
extern unsigned int D_001E3338;
extern unsigned char D_00214468[];
extern void func_0B7510(void *previous, void *id);
extern void func_026210(int index, unsigned char value, unsigned char bit);

void func_1AA6A0(SkillPointActor *actor)
{
    Links *links = actor->links;
    Progress *progress = &D_0021CC30;

    switch (progress->first_state) {
    case 0:
        break;
    case 1:
        if ((links->control->state_word & 0x00FFFF00u) == 0x00010100u) {
            progress->first_state = 2;
            progress->start_time = D_001E3338;
        }
        break;
    case 2:
        if (D_001E3338 - progress->start_time >= 1351)
            progress->first_state = 0x80;
        else if (links->first->state == 1) {
            func_0B7510(D_00214468, (void *)0x2B8);
            func_026210(0x79, 0xFF, 1);
            progress->first_state = 0x40;
        }
        break;
    }

    switch (progress->second_state) {
    case 0:
        break;
    case 1:
        if (links->second->state >= 4) {
            progress->second_state = 2;
            progress->second_latch = 0;
        }
        break;
    case 2:
        if (progress->second_latch != 0)
            progress->second_state = 0x80;
        else if (links->second->state == 11) {
            func_0B7510(D_00214468, (void *)0x2B8);
            func_026210(0x79, 0xFF, 0);
            progress->second_state = 0x40;
        }
        break;
    }
}
