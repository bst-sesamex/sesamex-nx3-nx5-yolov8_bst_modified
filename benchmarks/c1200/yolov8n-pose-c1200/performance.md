# yolov8_bst_modified · `yolov8n-pose-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolov8n-pose`

## Test environment

| Item | Value |
|---|---|
| Board | Aura · NX-5 (C1200) |
| System | BST OS `V2.1.1_20261210-224245_391612`, kernel `6.1.64-rt17` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.2.3`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-18 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **2.286 ms** (rounds: 2.294, 2.274, 2.286 ms, 50 inferences per round) |
| Equivalent rate | **437.40 FPS** |
| Probe latency | 2.303 ms |
| NPU memory | 10.9 MiB (weights 3.3 MiB, internal 5.2 MiB, I/O 2.5 MiB) |
| Stability | 2016 inferences in 5.00 s, 0 failures |
| Model UID | `0xe4219d29` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 65 × 80 × 80 × 1 | INT8 | DWH |
| out 1 | 65 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 65 × 20 × 20 × 1 | INT8 | DWH |
| out 3 | 51 × 80 × 80 × 1 | INT8 | DWH |
| out 4 | 51 × 40 × 40 × 1 | INT8 | DWH |
| out 5 | 51 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/yolov8n-pose-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 3,435,392 | `bec6e1ceed91f8ad5cacfdf2433613f6c1454bd99497c47a195376e15b471190` |
| `yolov8n-pose.ModelGraph.bin` | 72 | `482dcff259a53f99946de2242ea5a1c8b1a0f51d18b249dfbe6ed7378cd3034f` |
| `yolov8n-pose.ModelGraph.bin.txt` | 1,048 | `b8dc809ca963b4a3227d9d50ffde828f12dca95290ffdb62fea32fee7ecf2959` |
| `yolov8n-pose.meta` | 7,117 | `b7fb40b0d8ee61313c10543483a9dae52aa8759bdb5d3323011ad5f6ca4057d2` |
| `yolov8n-pose.sdag.bin` | 15,872 | `11bb08c9a496fd2d0f08cdd369316bf739c95c0aafec22dd9220d034b28a8209` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov8n-pose-c1200
```
