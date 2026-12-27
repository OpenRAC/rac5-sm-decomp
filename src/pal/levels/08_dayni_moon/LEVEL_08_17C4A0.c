/* RAC5 role
 * Symbol: func_17C4A0
 * Name: ResetVehicleItemCycle
 * Kind: descriptive
 * Subsystem: Metalis / Vehicles
 * Confidence: high
 * Behavior: After the arena transition, releases the active item and restarts the
 *   250-frame wait. In state two also releases the nested object first.
 * Evidence: SetArenaPaused calls this reset. State three uses the released item slot
 *   and both paths clear the link they used.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x17D7D8
 */
typedef struct Object { unsigned char pad[0x45]; unsigned char state; unsigned char pad2[0x58-0x46]; unsigned char *data; unsigned char pad3[0x70-0x5c]; float timer; } Object;
extern void func_21CFF0(Object *, int);
extern void func_0845F8(char *, int);
extern void func_084758(char *);
extern void func_07C9C8(unsigned char *);
void func_17C4A0(Object *object, int transitioning)
{
    unsigned char *data;
    func_21CFF0(object, transitioning);
    data=object->data;
    if (!transitioning) {
        if (object->state==2) {
            char *item=*(char **)(data+0x60);
            char *sub=*(char **)(*(char **)(item+0x58)+0x18);
            func_0845F8(sub,1);
            if (*(unsigned int *)(sub+0x64)&6) func_084758(sub);
            func_0845F8(item,1);
            if (*(unsigned int *)(item+0x64)&6) func_084758(item);
            *(char **)(data+0x60)=0;
        } else if (object->state==3) {
            char *item=*(char **)(data+0x64);
            func_0845F8(item,1);
            if (*(unsigned int *)(item+0x64)&6) func_084758(item);
            *(char **)(data+0x64)=0;
        }
        object->state=0;
        object->timer=250.0f;
        func_07C9C8(data);
    }
}
