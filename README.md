# Local LLM Instrumentation, Tracing, and Replay Platform

**[Open the interactive web demo](https://layerscope-sidg.vercel.app)** · [Demo scope, limitations and local setup](WEB_DEMO.md)

A lightweight telemetry and diagnostic tool for local transformer models, written in C++ using FTXUI.

## Overview
This platform serves as a visualizer to understand how data propagates through the layers of an LLM. It intercepts the forward pass non-invasively (e.g., via `llama.cpp` ggml graph callbacks) and extracts metadata and activations from submodules like embeddings, attention, and MLPs.

## Features
- **Model Topology**: Tree view of the model architecture.
- **Live Packet Stream**: Real-time layer execution logs.
- **Attention Matrix Visualizer**: Visual representation of attention weights.
- **Runtime Metrics Inspector**: Latency, tensor shapes, and sparsity rates.
- **Numerical Anomaly Ledger**: Detects and logs outlier features and clipping risks.
 
## Build Instructions
1. Ensure you have CMake and a C++ compiler installed.
2. Clone the repository and navigate into it.
3. Run the following commands:
   ```bash
   mkdir build
   cd build
   cmake ..
   cmake --build . --config Release
   ```
4. Run the executable generated in the build directory.
