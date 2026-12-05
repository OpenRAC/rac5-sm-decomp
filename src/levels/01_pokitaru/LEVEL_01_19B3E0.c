/* LEVEL_01:0x19B3E0. Dispatches the ammo pickup update by state. */
typedef struct {
    char pad00[0x45];
    unsigned char state;
} AmmoPickup;

extern unsigned int D_0020895C;
extern void func_19BC40(AmmoPickup *, int);
extern void func_19B598(AmmoPickup *);
extern void func_19B480(AmmoPickup *);
extern void func_19B5B8(AmmoPickup *);
extern void func_19B5F0(AmmoPickup *);

void func_19B3E0(AmmoPickup *pickup)
{
    switch (pickup->state) {
    case 0:
        ++D_0020895C;
        func_19BC40(pickup, 1);
        break;
    case 2:
        func_19B598(pickup);
        break;
    case 1:
        func_19B480(pickup);
        break;
    case 4:
        func_19B5B8(pickup);
        break;
    case 3:
        func_19B5F0(pickup);
        break;
    }
}
