# yolov8_bst_modified · `yolov8n-seg-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolov8n-seg`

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
| Latency (median) | **2.483 ms** (rounds: 2.482, 2.492, 2.483 ms, 50 inferences per round) |
| Equivalent rate | **402.80 FPS** |
| Probe latency | 2.567 ms |
| NPU memory | 10.9 MiB (weights 3.3 MiB, internal 3.8 MiB, I/O 3.7 MiB) |
| Stability | 1836 inferences in 5.00 s, 0 failures |
| Model UID | `0x3b4a7cfc` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 144 × 80 × 80 × 1 | INT8 | DWH |
| out 1 | 144 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 144 × 20 × 20 × 1 | INT8 | DWH |
| out 3 | 32 × 80 × 80 × 1 | INT8 | DWH |
| out 4 | 32 × 40 × 40 × 1 | INT8 | DWH |
| out 5 | 32 × 20 × 20 × 1 | INT8 | DWH |
| out 6 | 32 × 160 × 160 × 1 | UINT8 | DWH |

## Package

Directory `model/c1200/yolov8n-seg-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 3,467,136 | `b75bcf0c8c25fd3632c0abaf311ffcca6919fe9b39699fdd6025ed2960d6e969` |
| `yolov8n-seg.ModelGraph.bin` | 72 | `482dcff259a53f99946de2242ea5a1c8b1a0f51d18b249dfbe6ed7378cd3034f` |
| `yolov8n-seg.ModelGraph.bin.txt` | 1,048 | `b8dc809ca963b4a3227d9d50ffde828f12dca95290ffdb62fea32fee7ecf2959` |
| `yolov8n-seg.meta` | 10,710 | `ed15fdc7b566d5218946eeafe8eb24e08114a8a4e7e14757f4b47a037e530b0d` |
| `yolov8n-seg.sdag.bin` | 16,128 | `73d0c42f1311cabc668100cc142581b15cd47041917e1c38875588c897946327` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov8n-seg-c1200
```
