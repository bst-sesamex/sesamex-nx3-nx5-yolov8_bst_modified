# yolov8_bst_modified · `yolov8n-det-c1200`

NX-5 (C1200) · BSTNNX `8.3.1-de1720ad` · model `yolov8n-det`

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
| Latency (median) | **2.335 ms** (rounds: 2.322, 2.335, 2.336 ms, 50 inferences per round) |
| Equivalent rate | **428.25 FPS** |
| Probe latency | 2.401 ms |
| NPU memory | 10.6 MiB (weights 3.1 MiB, internal 4.8 MiB, I/O 2.7 MiB) |
| Stability | 1978 inferences in 5.00 s, 0 failures |
| Model UID | `0x866e2c8b` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 144 × 80 × 80 × 1 | INT8 | DWH |
| out 1 | 144 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 144 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/c1200/yolov8n-det-c1200/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 3,211,136 | `714c0a38060e3e4d9d30b64e50d6d0440db3dd991f851efdf1cb872056c90a00` |
| `yolov8n-det.ModelGraph.bin` | 72 | `482dcff259a53f99946de2242ea5a1c8b1a0f51d18b249dfbe6ed7378cd3034f` |
| `yolov8n-det.ModelGraph.bin.txt` | 1,048 | `b8dc809ca963b4a3227d9d50ffde828f12dca95290ffdb62fea32fee7ecf2959` |
| `yolov8n-det.meta` | 8,420 | `87c2275bab16e699401435cdd2d4befea090a39c68045ef7f51db7730169a95b` |
| `yolov8n-det.sdag.bin` | 15,360 | `c4e98f994e28a0b24b5e8cdc2b4b0dbeeaaf4cb5e62a9876398004b5aae4b50b` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/c1200/yolov8n-det-c1200
```
