/* Test a trigger volume against the module position. Keep the reference symbol. */
struct TriggerVolume;
extern int func_0008B060(const struct TriggerVolume *volume, const float *point);
extern float D_00247060[];

int _cleanup_r(void *trigger)
{
    return func_0008B060(trigger, D_00247060);
}
