# LayerScope · LLM instrumentation — free web demo

Inspect transformer execution with a synthetic replay console or import your own packet traces.

The original research/native/backend files are preserved. The browser implementation is in `web/`; Vercel serves that directory with no build dependencies, API keys, database, or paid compute.

Run locally: `python -m http.server 8080 --directory web`. Test the calculation/data boundary with `node --test web/model.test.mjs`.

This is explicitly a synthetic fixture replay, matching the native repository’s MockDataGenerator prototype. No local model is connected and the llama.cpp callback remains a stub in the native source. Import JSON packets to inspect actual externally collected traces; a sample export defines the accepted shape. No real attention weights are claimed.

Design: industrial oscilloscope / dark phosphor, orange signals and precision monospace. Responsive layouts, keyboard-operable controls, reduced-motion support, text alternatives for charts, and downloadable outputs are included.
