    ShrapnelState *state = object->state;
    Vec3 sample;

    (void)frameDelta;
    if (!UPDATE_PARTICLE_STATE(object, state, PARTICLE_OPTIONS, 1.0f))
        return;
    if (object->mode == 0) {
        if (normalize(&sample, &state->velocity)) {
            ACCUMULATE_PARTICLE_BURST(&object->position, &sample, &PARTICLE_BURST, &state->accumulator);
            if ((float)rand() * (1.0f / 2147483648.0f) <= 1.0f / 6.0f) {
                sample.x = -sample.x;
                sample.y = -sample.y;
                sample.z = -sample.z;
                EMIT_BURST(&object->position, &sample, &PARTICLE_EMITTER, 0);
            }
        }
    } else if (PARTICLE_OPTIONS[1] <= object->lifetime) {
        const float randScale = 1.0f / 2147483648.0f;

        if ((float)rand() * randScale <= 0.008333333767950535f) {
            float angle;
            float cosine;
            float sine;
            float xy;
            float distance;

            sample.z = (float)rand() * (2.0f * randScale) - 1.0f;
            angle = (float)rand() * (6.2831855f * randScale) - 3.1415927f;
            cosine = cosf(angle);
            sine = sqrtf(1.0f - cosine * cosine);
            if (angle < 0.0f)
                sine = -sine;
            xy = sqrtf(1.0f - sample.z * sample.z);
            sample.x = cosine * xy;
            sample.y = sine * xy;
            distance = PARTICLE_OPTIONS[0];
            distance *= (float)rand() * randScale;
            offset_sample(&sample, &object->position, distance);
            EMIT_RADIUS_SAMPLE(&sample, &PARTICLE_EMITTER, 0);
        }
    }
