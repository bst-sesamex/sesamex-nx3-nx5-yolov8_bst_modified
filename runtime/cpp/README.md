English | [简体中文](./README_cn.md)

# YOLOv8 (BST ReLU Modified) C++ Runtime

Use the SDK container supplied for the target platform. Run platform examples separately, starting in a fresh shell at the repository root and loading only the target SDK environment.

Standalone C++ inference and benchmark runtime for BST ReLU-modified YOLOv8n (`yolov8n-det`, `yolov8n-seg`, `yolov8n-pose`) on **Black Sesame Kalos A1000 (NX-3000)** and **Aura C1200 (NX-5000)**.

## 1. Cross-Compilation

Cross-compile inside the target SDK Docker container (prebuilt AArch64 binaries are already included under `../prebuild/`):

```bash
# Aura C1200 (inside hanhai-sdk-manager C1200 container)
./build.sh c1200
# -> ../prebuild/yolov8_bst_modified-c1200

# Kalos A1000 (inside hanhai-sdk-manager A1000 container)
./build.sh a1000
# -> ../prebuild/yolov8_bst_modified-a1000
```

## 2. Running on Board

```bash
# Auto-detect platform (or pass -C1200 / -A1000 explicitly)
./run_demo.sh -C1200
./run_demo.sh -A1000
```

### Direct Binary Usage

```bash
../prebuild/yolov8_bst_modified-c1200 \
  -i ../../test_data/bus.jpg \
  -m ../../model/c1200/yolov8n-det-c1200 \
  -o output/bus_det.jpg \
  -t det -w 10 -n 50
```

| Flag | Description | Default |
|---|---|---|
| `-i` | Input image path | `./input.jpg` |
| `-m` | Model directory containing `.meta` | `./model` |
| `-o` | Output visualization image path | `./inferresult.jpg` |
| `-t` / `--type` | Task type: `det`, `seg`, or `pose` | `det` |
| `-w` | Warmup iterations | `1` |
| `-n` | Timed benchmark iterations | `1` |
| `-e` / `--engine` | Target engine: `auto`, `top`, or `lite` | `auto` |
| `-q` | Quiet mode (suppress per-box stdout) | off |
