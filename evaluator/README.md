English | [简体中文](./README_cn.md)

# YOLOv8 (BST ReLU Modified) Evaluation & Benchmarks

## NPU inference benchmark

2026-12-18 · libbsnnrt 0.13.0 · firmware master-v8.0.0 · automatic engine selection.

| Board | System | Kernel | bstnpu driver |
|---|---|---|---|
| NX-3000-D008-M | 2.1.0_20261117-001338_371859 | 5.10.59+2.0.0-rt52 | 0.1.5 |
| NX-5000-D016-M | V2.1.1_20261210-224245_391612 | 6.1.64-rt17 | 0.2.3 |

Each package runs with random inputs and batch size 1. After one warm-up, a monotonic clock on the board measures only `bsnn_run` and `bsnn_wait`. Input copies, explicit memory synchronization and CPU pre- and post-processing are excluded. Each of three rounds averages N calls. The reported latency is the median of the three round means. Equivalent FPS is 1000 divided by latency in milliseconds.

An independent two-call probe sets N to 50 below 15 ms, 20 from 15 to under 80 ms, 8 from 80 to under 300 ms, or 3 at 300 ms and above. Single-package rates use unrounded latency. Split estimates add the reported millisecond values. A separate stability test runs for at least five seconds and counts calls by completion status. Numbered links lead to the reports. Timing does not verify accuracy.

| Model | Packages | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `yolov8n-det` | 1 | 4.395 / 227.53 ([1](../benchmarks/a1000/yolov8n-det-a1000/performance.md)) | 2.335 / 428.25 ([1](../benchmarks/c1200/yolov8n-det-c1200/performance.md)) |
| `yolov8n-pose` | 1 | 4.416 / 226.46 ([1](../benchmarks/a1000/yolov8n-pose-a1000/performance.md)) | 2.286 / 437.40 ([1](../benchmarks/c1200/yolov8n-pose-c1200/performance.md)) |
| `yolov8n-seg` | 1 | 4.592 / 217.75 ([1](../benchmarks/a1000/yolov8n-seg-a1000/performance.md)) | 2.483 / 402.80 ([1](../benchmarks/c1200/yolov8n-seg-c1200/performance.md)) |

### Reproduce on the board

Install g++ with C++17 support and the libbsnnrt and libbsrpc development files on the board. Start Bash at the repository root and select the target platform.

```bash
CHIP=c1200  # NX-5000-D016-M: c1200, NX-3000-D008-M: a1000
sh tools/bench/build.sh
for pkg in model/"$CHIP"/*/; do
    [ -f "$pkg/weights.bin" ] || continue
    printf "%s\n" "$pkg"
    sh tools/benchmark.sh "$pkg" || break
done
```

> The following demo measurements are separate references. Accuracy results are from earlier evaluations. This benchmark measured performance only. The demo uses a median of individual calls. Its end-to-end figure sums preprocessing, run + wait and postprocessing, excluding internal input copies and explicit synchronization.

This document summarizes on-board performance benchmarks on **NX-5000-D016-M** and **NX-3000-D008-M** as well as Float vs. INT8 Quantized ONNX accuracy across all three BST ReLU-modified YOLOv8n tasks (`yolov8n-det`, `yolov8n-seg`, `yolov8n-pose`).

## 1. Test Environment & Protocol

- **Compiler / Quantizer**: BSTNNX `8.3.1` (`commit de1720ad`, `accuracy_level: 1`, `last_conv_activation_perchannel: false`, `50` letterboxed COCO `val2017` calibration images)
- **NX-5000-D016-M**: `libbsnnrt.so v0.13.0`, `k-space bstnpu-v0.2.3`, `fw master-v8.0.0`
- **NX-3000-D008-M**: `libbsnnrt.so v0.13.0`, `k-space bstnpu-v0.1.5`, `fw master-v8.0.0`
- **Performance Protocol**:
  - `bsnn_sample_internal` measured throughput in multi-frame queue mode and latency in single-frame mode (`-p 1`), with 50 iterations per mode.
  - C++ `yolov8_bst_modified-{c1200,a1000}`: post-warmup monotonic clock around synchronous `bsnn_run + bsnn_wait` (`-w 10 -n 50` on NX-5000-D016-M, `-w 5 -n 20` on NX-3000-D008-M).
- **Accuracy Protocol**:
  - **100 held-out COCO `val2017` images** strictly disjoint from the 50 calibration images.
  - Float ONNX (`conversion/assets/<variant>/<variant>-bst.onnx`) vs. Stage 300 Quantized ONNX (`pure_onnx_quant_model.onnx`) evaluated with identical `640×640` letterbox RGB (`scale=1/256`) preprocessing.

---

## 2. Aura C1200 On-Board Benchmarks

| Model | Task | CMA Total | `bsnn_sample` Queue FPS | `bsnn_sample` `-p 1` FPS | C++ NPU Mean / Med (ms) | C++ NPU Med FPS | Prep / Post (ms) | C++ E2E Mean (ms / FPS) | `bus.jpg` Objs |
|---|---|---:|---:|---:|---:|---:|---:|---:|:---:|
| `yolov8n-det` | Det | 10.58 MB | 447.54 | 307.08 | 2.398 / 2.393 | **417.80** | 1.716 / 0.946 | 5.060 / 197.63 | 6 |
| `yolov8n-seg` | Seg | 10.89 MB | 418.72 | 306.58 | 2.550 / 2.547 | **392.62** | 1.689 / 0.944 | 5.182 / 192.96 | 7 |
| `yolov8n-pose` | Pose | 10.93 MB | 457.31 | 306.80 | 2.391 / 2.359 | **423.91** | 1.678 / 0.121 | 4.191 / 238.63 | 3 |

All 3 Python demos (`pybsnn_demo.py`, `pybsnn_seg_demo.py`, `pybsnn_pose_demo.py`) passed on NX-5000-D016-M (`7.759 ms` / 6 objs, `13.239 ms` / 7 objs, `7.009 ms` / 3 persons).

---

## 3. Kalos A1000 On-Board Benchmarks

| Model | Task | CMA Total | `bsnn_sample` Queue FPS | `bsnn_sample` `-p 1` FPS | C++ NPU Mean / Med (ms) | C++ NPU Med FPS | Prep / Post (ms) | C++ E2E Mean (ms / FPS) | `bus.jpg` Objs |
|---|---|---:|---:|---:|---:|---:|---:|---:|:---:|
| `yolov8n-det` | Det | 10.20 MB | 357.05 | 219.70 | 4.667 / 4.665 | **214.39** | 5.549 / 3.170 | 13.386 / 74.70 | 6 |
| `yolov8n-seg` | Seg | 10.50 MB | 334.40 | 179.37 | 4.873 / 4.867 | **205.49** | 5.585 / 3.292 | 13.750 / 72.73 | 7 |
| `yolov8n-pose` | Pose | 10.51 MB | 347.21 | 217.01 | 4.686 / 4.682 | **213.58** | 5.467 / 0.436 | 10.589 / 94.44 | 3 |

All 3 Python demos (`pybsnn_demo.py`, `pybsnn_seg_demo.py`, `pybsnn_pose_demo.py`) passed on NX-3000-D008-M (`37.387 ms` / 6 objs, `67.883 ms` / 7 objs, `31.910 ms` / 3 persons).

---

## 4. Float vs. Quantized Accuracy (100 Held-Out COCO `val2017` Images)

### 4.1 Tier 1: Numerical Fidelity (Output Tensors)

| Model | Mean Cosine Similarity | Mean MSE | Mean PSNR (dB) |
|---|---:|---:|---:|
| `yolov8n-det` | **0.9974** | 0.7852 | 35.26 |
| `yolov8n-seg` | **0.9759** | 0.3061 | 31.84 |
| `yolov8n-pose` | **0.9526** | 0.2408 | 32.75 |

### 4.2 Tier 2: Downstream COCO Metrics

| Model | Metric | Float ONNX | Quant ONNX | Delta |
|---|---|---:|---:|---:|
| `yolov8n-det` | Box `mAP50-95` | 0.3710 | 0.3709 | **-0.0001** |
| `yolov8n-det` | Box `mAP50` | 0.5244 | 0.5303 | **+0.0059** |
| `yolov8n-seg` | Box `mAP50-95` | 0.4006 | 0.3917 | -0.0089 |
| `yolov8n-seg` | Mask `mAP50-95` | 0.2818 | 0.2792 | **-0.0026** |
| `yolov8n-seg` | Mask `mAP50` | 0.5429 | 0.5089 | -0.0340 |
| `yolov8n-pose` | Box `mAP50-95` | 0.6981 | 0.6869 | -0.0113 |
| `yolov8n-pose` | Pose `mAP50-95` | 0.6362 | 0.5997 | **-0.0365** |
| `yolov8n-pose` | Pose `mAP50` | 0.8526 | 0.8372 | -0.0154 |

Both NX-3000-D008-M and NX-5000-D016-M share identical Stage 300/301 quantized weights and numerical metrics.
