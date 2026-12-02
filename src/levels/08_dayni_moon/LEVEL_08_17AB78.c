/* LEVEL_08:0x17AB78 -- placement copy of LEVEL_04_16F7D0.c: returns zero in state 3, for the same link value, or when the squared distance between two positions exceeds four; otherwise calls a follow-up and returns one. */

struct Target;
typedef void (*ArrivalCallback)(struct Target *target, int mode);

struct Target {
    char pad0[0x30];
    float pos[4];
    char pad40[0x18];
    unsigned char *data;
};

typedef struct {
    float dir[3];
    float speed;
    char pad10[4];
    struct Target *target;
    ArrivalCallback arrive;
    int mode;
} Homing;

struct Pickup {
    char pad0[0x30];
    float pos[3];
    char pad3C[9];
    unsigned char mode;
    char pad46[0x12];
    Homing *h;
};

extern void func_17B338(struct Pickup *pickup, struct Target *target, ArrivalCallback arrive);

int func_17AB78(struct Pickup *pickup, struct Target *target, ArrivalCallback arrive, int mode)
{
    Homing *h = pickup->h;
    float *p;
    float *q;
    float dx;
    float dy;
    float dz;
    float d2;

    if (pickup->mode == 3) {
        return 0;
    }
    if (h->mode == mode) {
        return 0;
    }
    p = pickup->pos;
    q = target->pos;
    dx = target->pos[0] - pickup->pos[0];
    dy = q[1] - p[1];
    dz = q[2] - p[2];
    d2 = dx * dx + dy * dy + dz * dz;
    if (!(4.0f < d2)) {
        func_17B338(pickup, target, arrive);
        return 1;
    }
    return 0;
}
