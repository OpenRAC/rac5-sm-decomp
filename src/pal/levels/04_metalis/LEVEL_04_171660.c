/* RAC5 role
 * Symbol: func_171660
 * Name: ResetVehiclePickupCycle
 * Kind: descriptive
 * Subsystem: Metalis / Vehicles
 * Confidence: high
 * Behavior: After the arena transition, releases the held pickup in state two or the
 *   released pickup in state three. Returns to state zero with a 125-frame delay.
 * Evidence: SetArenaPaused passes the transition flag. The base handler runs first and
 *   a pending transition skips cleanup.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x172988
 */
typedef struct Object { unsigned char pad[0x45]; unsigned char state; unsigned char pad2[0x58-0x46]; unsigned char *data; unsigned char pad3[0x70-0x5c]; float timer; } Object;
extern void func_1F2C80(Object *, int);
extern void func_07FAE8(char *, int);
extern void func_07FC48(char *);
extern void func_077E48(unsigned char *);
void func_171660(Object *object, int transitioning)
{
    unsigned char *data;
    func_1F2C80(object, transitioning);
    data=object->data;
    if (!transitioning) {
        if (object->state==2) {
            char *item=*(char **)(data+0x60);
            func_07FAE8(item,1);
            if (*(unsigned int *)(item+0x64)&6) func_07FC48(item);
            *(char **)(data+0x60)=0;
        } else if (object->state==3) {
            char *item=*(char **)(data+0x64);
            func_07FAE8(item,1);
            if (*(unsigned int *)(item+0x64)&6) func_07FC48(item);
            *(char **)(data+0x64)=0;
        }
        object->state=0;
        object->timer=125.0f;
        func_077E48(data);
    }
}
