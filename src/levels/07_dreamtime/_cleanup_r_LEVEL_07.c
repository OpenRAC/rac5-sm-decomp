extern char D_00245460[];
struct TriggerVolume;
extern int func_086800(const struct TriggerVolume *volume, const float *point);

void _cleanup_r(void *value)
{
    func_086800((const struct TriggerVolume *)value, (const float *)D_00245460);
}
