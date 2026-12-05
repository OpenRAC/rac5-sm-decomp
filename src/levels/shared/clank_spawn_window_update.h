    ClankEffectState *effect = actor->effect;
    float matrix[16];
    ClankEffectSpawn spawn;
    float progress;

    if (effect->pending == 0)
        return;

    if (effect->sample_position != 0) {
        func_079B18(actor, effect->effect_position, 2);
        effect->position_sampled = 1;
        func_1B6208(actor, effect->effect_position);
    }

    if (actor->state == 15 && func_0798C0((char *)actor) == 3) {
        progress = func_079528(actor);
        if (0.76666665f <= progress && progress <= 0.83333331f) {
            float x, y, z;
            func_079A38(actor, matrix, 16);
            x = matrix[12] + matrix[0] * 0.4f;
            y = matrix[13] + matrix[1] * 0.4f;
            z = matrix[14] + matrix[2] * 0.4f;
            spawn.preset = D_0020F720;
            spawn.position[0] = x;
            spawn.position[1] = y;
            spawn.position[2] = z;
            spawn.minimum_size = spawn.maximum_size = 0.1f;
            func_0F8A40(D_001F2A04, &spawn, 3, 0.0f, 0.0f);
        }
    }

    effect->pending = 0;
