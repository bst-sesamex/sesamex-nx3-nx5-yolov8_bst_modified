English | [简体中文](./README_cn.md)

# YOLOv8 (BST ReLU Modified)

Supported platforms: **NX-3000-D008-M** and **NX-5000-D016-M**.

High-FPS deployment package of BST ReLU-modified YOLOv8n (`yolov8n-det`, `yolov8n-seg`, `yolov8n-pose`): quantized BSTNNX 8.3.1 model packages, standalone Python & C++ runtimes, conversion configs, and verified hardware benchmarks.

## Overview

- **Tasks**: Object Detection (`det`), Instance Segmentation (`seg`), Pose Estimation (`pose`)
- The BST variant replaces SiLU with ReLU, outputs raw multi-scale heads and runs DFL decoding and NMS on the CPU. The mAP50-95 differences (quantized minus float) are −0.0001 for detection, −0.0026 for masks and −0.0365 for pose.
- **Upstream**: ultralytics/ultralytics (AGPL-3.0) — https://github.com/ultralytics/ultralytics

## NPU inference benchmark

Each package runs with random inputs and batch size 1. After one warm-up, a monotonic clock on the board measures only `bsnn_run` and `bsnn_wait`. Input copies, explicit memory synchronization and CPU pre- and post-processing are excluded. Each of three rounds averages N calls. The reported latency is the median of the three round means. Equivalent FPS is 1000 divided by latency in milliseconds.

| Model | Packages | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `yolov8n-det` | 1 | 4.395 / 227.53 ([1](benchmarks/a1000/yolov8n-det-a1000/performance.md)) | 2.335 / 428.25 ([1](benchmarks/c1200/yolov8n-det-c1200/performance.md)) |
| `yolov8n-pose` | 1 | 4.416 / 226.46 ([1](benchmarks/a1000/yolov8n-pose-a1000/performance.md)) | 2.286 / 437.40 ([1](benchmarks/c1200/yolov8n-pose-c1200/performance.md)) |
| `yolov8n-seg` | 1 | 4.592 / 217.75 ([1](benchmarks/a1000/yolov8n-seg-a1000/performance.md)) | 2.483 / 402.80 ([1](benchmarks/c1200/yolov8n-seg-c1200/performance.md)) |

Numbered links lead to individual reports. See [test conditions and reproduction commands](./evaluator/README.md).

The following demo measurements are separate references. Accuracy results are from earlier evaluations. This benchmark measured performance only. The demo uses a median of individual calls. Its end-to-end figure sums preprocessing, run + wait and postprocessing, excluding internal input copies and explicit synchronization.

## Supported models and task accuracy

| Model | Input | Task | Quant vs. Float mAP50-95 |
| --- | --- | --- | ---: |
| `yolov8n-det` | `640×640` | Detection | `0.3709` vs `0.3710` |
| `yolov8n-seg` | `640×640` | Segmentation | Mask `0.2792` vs `0.2818` |
| `yolov8n-pose` | `640×640` | Pose | Pose `0.5997` vs `0.6362` |

See [evaluator/README.md](./evaluator/README.md) for full `bsnn_sample_internal`, C++ E2E, Python runtime, and COCO accuracy tables.

## Repository Layout

```text
sesamex-nx3-nx5-yolov8_bst_modified/
├── LICENSE                         # MIT License
├── manifest.yaml                   # Package metadata
├── README.md / README_cn.md        # Bilingual overview
├── conversion/                     # ONNX assets & BSTNNX 8.3.1 NX-3000-D008-M/NX-5000-D016-M configs
├── evaluator/                      # Verified hardware benchmarks & COCO accuracy
├── model/                          # 5-file INT8 packages for a1000/ and c1200/
├── runtime/
│   ├── cpp/                        # Standalone C++ source, CMakeLists.txt, build.sh, run_demo.sh
│   ├── prebuild/                   # Verified AArch64 binaries (-a1000, -c1200)
│   └── python/                     # Standalone PyBSNN demos (det/seg/pose)
└── test_data/                      # Sample input image + verified board outputs
```

## Quick start

Copy the repository to the target board with its directory structure and executable permissions intact. Use `a1000` for NX-3000-D008-M and `c1200` for NX-5000-D016-M. The board needs libbsnnrt 0.13.0. The Python examples also require PyBSNN for the installed image, NumPy and OpenCV. Run each example separately from the repository root on the board.

### Python

```bash
(cd runtime/python && python3 pybsnn_demo.py)
(cd runtime/python && python3 pybsnn_seg_demo.py)
(cd runtime/python && python3 pybsnn_pose_demo.py)
```

### C++

Skip compilation when using the supplied binaries. The launcher selects the package for the detected board.

```bash
(cd runtime/cpp && bash run_demo.sh)
```

### Optional host cross-compilation

From the repository root in the SDK container supplied for the target board, choose one command for that platform.

```bash
# NX-5000-D016-M
(cd runtime/cpp && source /opt/bstos/c1200-jammy-arm64-sdk/environment-setup-sdk && bash build.sh c1200)
# NX-3000-D008-M
(cd runtime/cpp && source /opt/bstos/a1000b-jammy-arm64-sdk/environment-setup-sdk && bash build.sh a1000)
```

Deploy the resulting binary from `runtime/prebuild/` with the repository, including `model/`, `test_data/` and runtime dependencies. Run the C++ example above on the board.

For cross-compilation instructions, see [runtime/cpp/README.md](./runtime/cpp/README.md). For quantization and compilation, see [conversion/README.md](./conversion/README.md).
