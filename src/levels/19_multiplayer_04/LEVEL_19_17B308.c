/* LEVEL_19:0x17B308 -- placement copy of LEVEL_01_1C4940.c: searches a pointer table for a matching item. */
typedef struct SC { char pad_00[0x45]; unsigned char count; char pad_46[0x0E]; void **items; } SC;
struct TriggerVolume;
extern int func_076698(const struct TriggerVolume *volume, const float *point);
void *func_17B308(SC *c, void *key){ unsigned int i; void **p = c->items; for (i = 0; i < c->count; i++) { void *it = p[i]; if (it && func_076698((const struct TriggerVolume *)it, (const float *)key)) return it; } return 0; }
