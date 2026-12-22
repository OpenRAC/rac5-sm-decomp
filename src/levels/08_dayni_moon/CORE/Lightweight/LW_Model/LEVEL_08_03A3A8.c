/* RAC5 role
 * Symbol: func_03A3A8
 * Name: SubmitModelInstances
 * Kind: descriptive
 * Subsystem: Graphics / Light-weight models
 * Confidence: high
 * Behavior: Draws a batch of instances of a light-weight model by reading
 *   the command list of the wanted detail level, or of the nearest lower level
 *   that has one. Matrix commands load one matrix of the pose into one of six
 *   slots, a material command selects and starts a material, and a mask
 *   command chooses which draws are hidden. Each draw command adds one
 *   display-list call per instance followed by the packet tag of that draw. An
 *   end command stops the loop; nothing is returned.
 * Evidence: dlib_displist_add_call, db_dlist and func_0AC040 are the named
 *   display-list functions and the matrix upload. The accepted caller passes
 *   the first instance, the count and the context for each span. The use of
 *   the two words stored in D_0023F290 and D_0023F294 is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x03A3A8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x03A3A8 */
typedef struct {
    char bytes[16];
} QWdata;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad00[4];
    QWdata *next;
    QWdata *current;
} DLIB_DISPLIST;

struct DisplayState {
    char pad00[0x54];
    DLIB_DISPLIST *list;
};

typedef struct {
    char pad00[0x68];
    unsigned int flags;
    int passes;
    char pad70[0x88];
} Material;

typedef struct {
    QWdata *tags;
    unsigned short *lengths;
} Packets;

typedef struct {
    char pad00[0x18];
    unsigned int *commands[7];
} CommandTable;

typedef struct {
    char pad00[4];
    CommandTable *table;
    char pad08[0x2C];
    Material *materials;
    char pad38[0x48];
    Packets packets[8];
} Model;

typedef struct {
    char pad00[4];
    int second;
    int first;
    float offsetU;
    float offsetV;
    unsigned char hidden;
    unsigned char blend;
} Settings;

typedef struct {
    char pad00[0xBC];
    Matrix *matrices;
} Pose;

extern struct DisplayState db_dlist;
extern int D_0023F290[1];
extern int D_0023F294[1];

extern int func_0AC600(int mode);
extern void func_0AC040(int slot, void *matrix);
extern void func_0AC528(void);
extern void func_0AB470(float u, float v);
extern void func_09C0D0(Material *material, int pass, int blend, int d);
extern void dlib_add_call(DLIB_DISPLIST *list, void *packet) __asm__("dlib_displist_add_call__FP13DLIB_DISPLISTP6QWdata");

void func_03A3A8(char *instances, unsigned int count, Model *model, Settings *settings, Pose *pose, int detail)
{
    Material *material = 0;
    unsigned int *command;
    DLIB_DISPLIST *list;
    Packets *packets;
    int index;
    Matrix *matrices;
    unsigned int hidden;
    unsigned int blend;
    float u;
    float v;
    int done;
    unsigned int mask;

    D_0023F290[0] = settings->first;
    D_0023F294[0] = settings->second;
    matrices = pose->matrices;
    hidden = settings->hidden;
    blend = settings->blend;
    u = settings->offsetU;
    v = settings->offsetV;
    if (detail < 7) {
        command = model->table->commands[detail];
        while (command == 0 && detail > 0) {
            detail--;
            command = model->table->commands[detail];
        }
        do {
            if (command == 0)
                return;
            packets = &model->packets[detail];
            done = 0;
            mask = 1;
            func_0AC600(10);
        } while (0);
        index = 0;
        list = db_dlist.list;
        do {
            unsigned int word = *command;

            switch (word & 0xFF000000) {
            case 0x00000000:
            case 0x12000000:
            case 0x1D000000:
            case 0x9B000000:
            case 0xFD000000:
                break;
            case 0xFA000000:
            case 0xFB000000: {
                Matrix *matrix = &matrices[word & 0xFFFF];
                unsigned int slot = (word >> 16) & 0xF;

                if (slot < 6)
                    func_0AC040(slot + 6, matrix);
                break;
            }
            case 0x01000000:
                if (material->passes != 0 && (mask & hidden) == 0) {
                    unsigned int i;

                    for (i = 0; i < count; i++) {
                        dlib_add_call(list, instances + i * 0x90 + 0x10);
                        func_0AC528();
                        *list->current = packets->tags[index];
                        list->current = list->next;
                        list->next++;
                    }
                }
                command += packets->lengths[index] - 1;
                index++;
                break;
            case 0xFC000000:
                material = &model->materials[word & 0xF];
                if (material->flags & 0x40)
                    func_0AB470(u, v);
                func_09C0D0(material, 0, blend, 1);
                break;
            case 0xF9000000:
                mask = 1 << (word & 0xF);
                break;
            case 0xFE000000:
                done = 1;
                break;
            }
            command++;
        } while (!done);
    }
}
