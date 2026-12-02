/* Run the platform's timed update while its flag is clear and bit 9 is set. */
typedef struct {
    unsigned char reserved_00[0x40];
    float timer;
} Work;

typedef struct {
    unsigned int base[6];
    unsigned int links[2];
    unsigned int movement;
    unsigned int optional;
    unsigned int waypoints[3];
    unsigned char reserved_34[4];
    unsigned int controller;
} Settings;

typedef struct Actor Actor;
typedef struct {
    unsigned char reserved_00[0xDC];
    void (*update)(Actor *);
} Model;

struct Actor {
    unsigned char reserved_00[0x45];
    unsigned char state;
    unsigned char reserved_46[2];
    Model *model;
    unsigned char reserved_4C[8];
    Settings *settings;
    void *work;
    unsigned char reserved_5C[8];
    unsigned int flags;
};

extern int func_029068(unsigned int bit);
extern void func_073510(Actor *actor, float *timer);

void func_18A238(Actor *actor)
{
    Work *work = (Work *)actor->work;

    if (!(actor->flags & 0x20) && func_029068(9))
        func_073510(actor, &work->timer);
}
