English | [简体中文](./README_cn.md)

# YOLOv8 (BST ReLU Modified) Model Packages

See [current performance](../README.md) and [the per-package protocol](../evaluator/README.md). The following demo measurements are separate references. Accuracy results are from earlier evaluations. This benchmark measured performance only. The demo uses a median of individual calls. Its end-to-end figure sums preprocessing, run + wait and postprocessing, excluding internal input copies and explicit synchronization.

Pre-compiled BSTNNX 8.3.1 INT8 model packages for **Aura C1200 (`C1200`)** and **Kalos A1000 (`A1000B0`)**. Every package uses the standard 5-file layout (`weights.bin`, `<variant>.meta`, `<variant>.sdag.bin`, `<variant>.ModelGraph.bin`, `<variant>.ModelGraph.bin.txt`).

## 1. Directory Layout

```text
model/
├── a1000/
│   ├── yolov8n-det-a1000/     # 5-file package (weights.bin, .meta, .sdag.bin, .ModelGraph.bin, .ModelGraph.bin.txt)
│   ├── yolov8n-seg-a1000/
│   └── yolov8n-pose-a1000/
└── c1200/
    ├── yolov8n-det-c1200/
    ├── yolov8n-seg-c1200/
    └── yolov8n-pose-c1200/
```

## 2. Aura C1200 (`C1200`) Packages & Performance

| Model | Input | Weights | CMA Total | `bsnn_sample` Queue FPS | `bsnn_sample` `-p 1` FPS | C++ NPU Med (ms / FPS) |
|---|---|---:|---:|---:|---:|---:|
| `yolov8n-det-c1200` | `3×640×640` RGB888P | 3.06 MB | 10.58 MB | 447.54 | 307.08 | 2.393 ms (**417.80**) |
| `yolov8n-seg-c1200` | `3×640×640` RGB888P | 3.31 MB | 10.89 MB | 418.72 | 306.58 | 2.547 ms (**392.62**) |
| `yolov8n-pose-c1200` | `3×640×640` RGB888P | 3.28 MB | 10.93 MB | 457.31 | 306.80 | 2.359 ms (**423.91**) |

## 3. Kalos A1000 (`A1000B0`) Packages & Performance

| Model | Input | Weights | CMA Total | `bsnn_sample` Queue FPS | `bsnn_sample` `-p 1` FPS | C++ NPU Med (ms / FPS) |
|---|---|---:|---:|---:|---:|---:|
| `yolov8n-det-a1000` | `3×640×640` RGB888P | 3.06 MB | 10.20 MB | 357.05 | 219.70 | 4.665 ms (**214.39**) |
| `yolov8n-seg-a1000` | `3×640×640` RGB888P | 3.31 MB | 10.50 MB | 334.40 | 179.37 | 4.867 ms (**205.49**) |
| `yolov8n-pose-a1000` | `3×640×640` RGB888P | 3.28 MB | 10.51 MB | 347.21 | 217.01 | 4.682 ms (**213.58**) |
