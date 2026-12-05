    Settings *settings = root->settings;
    Root *particle;

    root->elapsed += 0.033333333333333333f;
    if (root->elapsed >= settings->interval) {
        root->elapsed = 0.0f;
        func_077EA8(root);
        if (settings->emit_extra)
            func_077F58(&root->extra_emitter);
    }

    particle = root->next;
    if (particle != root) {
        do {
            func_075AC0(particle, root);
            particle = particle->next;
        } while (particle != root);
    }
