# yolov8_bst_modified · `yolov8n-pose-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolov8n-pose`

## Test environment

| Item | Value |
|---|---|
| Board | Kalos · NX-3 (A1000) |
| System | BST OS `2.1.0_20261117-001338_371859`, kernel `5.10.59+2.0.0-rt52` |
| Runtime | libbsnnrt `0.13.0`, bstnpu `0.1.5`, firmware `master-v8.0.0`, auto engine |
| Tool | `tools/bench/bsnn_bench` (native C++17 build) |
| Method | Random input, batch 1. One untimed warm-up. Each of three rounds averages N synchronous `bsnn_run` + `bsnn_wait` calls. Report the median of the round means. Exclude input copies, explicit memory synchronization, CPU preprocessing and postprocessing. |
| Round length | A separate probe selects 50, 20, 8 or 3 calls per round at thresholds of 15, 80 and 300 ms. |
| Stability | Separate back-to-back run for at least 5 seconds after timing. |
| Date | 2026-12-18 |

## Results

| Item | Value |
|---|---|
| Timing status | Completed |
| Latency (median) | **4.416 ms** (rounds: 4.418, 4.416, 4.412 ms, 50 inferences per round) |
| Equivalent rate | **226.46 FPS** |
| Probe latency | 4.434 ms |
| NPU memory | 10.5 MiB (weights 3.3 MiB, internal 4.9 MiB, I/O 2.3 MiB) |
| Stability | 1048 inferences in 5.00 s, 0 failures |
| Model UID | `0x64e877ad` |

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

Directory `model/a1000/yolov8n-pose-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 3,435,392 | `c083e1996b0acfd448e5b37473c73aecbc7e88fdd5eb3365bb15d75753012b63` |
| `yolov8n-pose.ModelGraph.bin` | 72 | `482dcff259a53f99946de2242ea5a1c8b1a0f51d18b249dfbe6ed7378cd3034f` |
| `yolov8n-pose.ModelGraph.bin.txt` | 1,048 | `b8dc809ca963b4a3227d9d50ffde828f12dca95290ffdb62fea32fee7ecf2959` |
| `yolov8n-pose.meta` | 7,119 | `e6b50e01267f6879b8438a8e04e0d8348f55d1bbb5eb9cc62e7e822909616a56` |
| `yolov8n-pose.sdag.bin` | 16,128 | `3f3efee73d12973e0243b89e80650b2f48c4f83bf32e5899174bfeeec4cc60f1` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov8n-pose-a1000
```
