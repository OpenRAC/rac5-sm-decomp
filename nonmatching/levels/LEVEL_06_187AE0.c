/*
 * LEVEL_06.REL [0x187AE0, 0x187DEC).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 744 of 780 bytes with 194 differing words. First
 * difference +0x4.
 * Reopen on sequential allocation branches and animation-path register lifetimes.
 * Review the accepted caller's nominal return declaration during integration.
 */
typedef struct {
    unsigned char reserved_00[0x44];
    int mode;
} Settings;

typedef struct {
    int control;
    unsigned char reserved_04;
    unsigned char enabled;
    unsigned char reserved_06[2];
    unsigned int color;
    unsigned char reserved_0C[0xC];
    float size;
    unsigned int end_color;
    unsigned char reserved_20[0xC];
    float step;
} Effect;

typedef struct {
    int control;
    unsigned char enabled;
    unsigned char reserved_05[3];
    unsigned int color;
    unsigned char reserved_0C[0xC];
    int counter;
} OtherEffect;

typedef struct {
    unsigned char reserved_00[0x18];
    char animation[0x6C];
    char blend[8];
    char *anim_data;
    unsigned char reserved_90[4];
    Effect *first;
    Effect *second;
    Effect *third;
    OtherEffect *other;
    unsigned char reserved_A4[0x36];
    unsigned char phase;
} Work;

typedef struct {
    unsigned char reserved_00[8];
    char **animation;
    unsigned char reserved_0C[0x28];
} Part;

typedef struct {
    unsigned char reserved_00[4];
    Part *parts;
} Model;

typedef struct {
    unsigned char reserved_00[0x1C];
    int blend_count;
    unsigned char reserved_20[0x10];
    int animation_count;
    int animation_head;
    unsigned char reserved_38[0x74];
    char animation[0x28];
} Controller;

typedef struct {
    unsigned char reserved_00[0x40];
    Model *model;
    unsigned char part_index;
    unsigned char reserved_45[3];
    Controller *controller;
    unsigned char reserved_4C[8];
    Settings *settings;
    Work *work;
} Actor;

extern unsigned short D_00284B5C;
extern unsigned short D_00284B74;
extern unsigned short D_00284BD4;
extern void *func_08C818(int, int, unsigned int, int);
extern void *func_08C5D8(int, int, unsigned int, int);
extern int func_084C58(char *, char *);
extern void func_082798(void *, unsigned char, unsigned char);
extern void func_084CB0(char *, int);
extern int func_082A28(void *, void *);
extern void func_084CD8(void *, void *, float, float);
extern void func_081870(void *, int, float);
extern int func_084C18(void *, unsigned char *);
extern int func_084BE0(void *, int);

int func_187AE0(Actor *actor, int alternate)
{
    Work *work = actor->work;
    unsigned int second_color = 0xFF0000FFu;
    unsigned int third_color = 0x55FFFFFFu;
    unsigned int other_color = 0xFF0000FFu;
    Effect *effect;
    OtherEffect *other;
    Controller *controller;

    if (actor->settings->mode != 0) {
        second_color = 0xFFFF0000u;
        third_color = 0xFFFFFFFFu;
        other_color = 0x0FFFF000u;
    }

    if (work->first == 0) {
        effect = func_08C818(0, 1, D_00284B74, 1);
        if (effect == 0)
            return 0;
        effect->enabled = 1;
        effect->end_color = 0xFFFFFFFFu;
        effect->size = 0.05f;
        effect->step = 0.025f;
        effect->color = 0xFFFFFFFFu;
        effect->control = 0;
        work->first = effect;
    }

    if (work->second == 0) {
        effect = func_08C818(0, 1, D_00284B74, 1);
        if (effect == 0)
            return 0;
        effect->enabled = 1;
        effect->end_color = second_color;
        effect->size = 0.1f;
        effect->step = 0.05f;
        effect->color = second_color;
        effect->control = 0;
        work->second = effect;
    }

    if (work->other == 0) {
        other = func_08C5D8(0, 1, D_00284BD4, 1);
        if (other == 0)
            return 0;
        other->color = other_color;
        other->enabled = 1;
        other->control = 0;
        other->counter = 0;
        work->other = other;
    }

    if (work->third == 0) {
        effect = func_08C818(0, 1, D_00284B5C, 1);
        if (effect == 0)
            return 0;
        effect->end_color = third_color;
        effect->enabled = 1;
        effect->color = third_color;
        effect->control = 0;
        work->third = effect;
    }

    controller = actor->controller;
    if (controller->blend_count != 0)
        func_084C58((char *)controller, work->blend);
    controller = actor->controller;
    if (controller->animation_count != 0) {
        controller->animation_count = 0;
        actor->controller->animation_head = 0;
    }

    if (alternate == 0) {
        func_082798(work->animation, 6, 1);
        func_084CB0(work->blend, 6);
        func_082A28(actor->model->parts[actor->part_index].animation[0] + 0x1C0,
                    actor->controller->animation);
        func_084CD8(work->blend, actor->controller->animation, 0.0f, 0.0f);
        func_081870(work->anim_data + 0x14, 0, 0.0f);
        func_084C18(actor->controller, (unsigned char *)work->blend);
    } else {
        func_082798(work->animation, 0x11, 1);
        func_084BE0(actor->controller, (int)work->animation);
    }

    work->phase = 0;
    return 1;
}
