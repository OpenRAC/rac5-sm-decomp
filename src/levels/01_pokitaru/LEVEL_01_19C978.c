/* LEVEL_01:0x19C978. Updates the health pickup state and retires it when its countdown expires. */
typedef struct {
    char pad00[0x1c];
    float countdown;
} HealthState;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xe];
    HealthState *data;
} HealthPickup;

extern unsigned char D_00208A0C;
extern void func_19CEB0(HealthPickup *);
extern void func_19CB10(HealthPickup *);
extern void func_19CC90(HealthPickup *);
extern void func_19CDA0(HealthPickup *);
extern void func_19CDF0(HealthPickup *);
extern void func_07C670(HealthPickup *, int);

void func_19C978(HealthPickup *pickup)
{
    HealthState *data;
    float countdown;

    if (D_00208A0C) {
        func_19CEB0(pickup);
        D_00208A0C = 0;
    }
    switch (pickup->state) {
    case 6: func_19CB10(pickup); break;
    case 1: func_19CC90(pickup); break;
    case 3: func_19CDA0(pickup); break;
    case 2: func_19CDF0(pickup); break;
    case 5:
        data = pickup->data;
        countdown = data->countdown - 1.0f;
        data->countdown = countdown;
        if (countdown <= 0.0f) {
            func_07C670(pickup, 1);
        }
        break;
    }
}
