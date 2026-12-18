# yolov8_bst_modified · `yolov8n-seg-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolov8n-seg`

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
| Latency (median) | **4.592 ms** (rounds: 4.595, 4.592, 4.592 ms, 50 inferences per round) |
| Equivalent rate | **217.75 FPS** |
| Probe latency | 4.599 ms |
| NPU memory | 10.5 MiB (weights 3.3 MiB, internal 3.8 MiB, I/O 3.4 MiB) |
| Stability | 1000 inferences in 5.00 s, 0 failures |
| Model UID | `0x64611837` |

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

Directory `model/a1000/yolov8n-seg-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 3,467,136 | `a734c769d6e44e41e2d144e28760f065fd79f1c3e8dedcbb8c0d30c5cd620ea0` |
| `yolov8n-seg.ModelGraph.bin` | 72 | `482dcff259a53f99946de2242ea5a1c8b1a0f51d18b249dfbe6ed7378cd3034f` |
| `yolov8n-seg.ModelGraph.bin.txt` | 1,048 | `b8dc809ca963b4a3227d9d50ffde828f12dca95290ffdb62fea32fee7ecf2959` |
| `yolov8n-seg.meta` | 10,713 | `53f651c4db12fc98aec1c2e1d0296cdfa5c7834ad865d59ee726caf24fe634d3` |
| `yolov8n-seg.sdag.bin` | 16,384 | `746e74aba1fa739c7a3091f4888ff32e4d974b6f05e6f293849be69b96041529` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov8n-seg-a1000
```
