# yolov8_bst_modified · `yolov8n-det-a1000`

NX-3 (A1000) · BSTNNX `8.3.1-de1720ad` · model `yolov8n-det`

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
| Latency (median) | **4.395 ms** (rounds: 4.398, 4.395, 4.394 ms, 50 inferences per round) |
| Equivalent rate | **227.53 FPS** |
| Probe latency | 4.410 ms |
| NPU memory | 10.2 MiB (weights 3.1 MiB, internal 4.8 MiB, I/O 2.3 MiB) |
| Stability | 1059 inferences in 5.00 s, 0 failures |
| Model UID | `0x4067ef06` |

Equivalent FPS uses the unrounded package latency. A split-model estimate sums the displayed per-package latencies once each, excluding inter-stage work and repeated calls. Stability counts use a separate wall-clock interval. This timing test does not validate output accuracy.

## Inputs and outputs

| Tensor | Shape in metadata order | Type | Layout |
|---|---|---|---|
| in 0 | 640 × 640 × 3 × 1 | UINT8 | WHD |
| out 0 | 144 × 80 × 80 × 1 | INT8 | DWH |
| out 1 | 144 × 40 × 40 × 1 | INT8 | DWH |
| out 2 | 144 × 20 × 20 × 1 | INT8 | DWH |

## Package

Directory `model/a1000/yolov8n-det-a1000/`

| File | Size (bytes) | SHA256 |
|---|---:|---|
| `weights.bin` | 3,211,136 | `008288799d21ce49cb14074ce9591204efd7115d14ba2baa3ac8958c70995487` |
| `yolov8n-det.ModelGraph.bin` | 72 | `482dcff259a53f99946de2242ea5a1c8b1a0f51d18b249dfbe6ed7378cd3034f` |
| `yolov8n-det.ModelGraph.bin.txt` | 1,048 | `b8dc809ca963b4a3227d9d50ffde828f12dca95290ffdb62fea32fee7ecf2959` |
| `yolov8n-det.meta` | 8,422 | `52cc7bb6891f860460fa38e5bcfa2ce47684309b1795d81e74be50411b064762` |
| `yolov8n-det.sdag.bin` | 15,616 | `cafcfc1c5728b4939378ef7ec8802eda2df478c661433b93919633e21984473f` |

## Reproduce

Run in the repository root on the target board.

```bash
sh tools/bench/build.sh
sh tools/benchmark.sh model/a1000/yolov8n-det-a1000
```
