[English](./README.md) | 简体中文

# YOLOv8（BST ReLU 修改版）评测与基准报告

## NPU 推理基准

2026-12-18 · libbsnnrt 0.13.0 · 固件 master-v8.0.0 · 自动选核。

| 板卡 | 系统 | 内核 | bstnpu 驱动 |
|---|---|---|---|
| NX-3000-D008-M | 2.1.0_20261117-001338_371859 | 5.10.59+2.0.0-rt52 | 0.1.5 |
| NX-5000-D016-M | V2.1.1_20261210-224245_391612 | 6.1.64-rt17 | 0.2.3 |

每个模型包使用随机输入，batch 为 1。首次预热后，在板端用单调时钟仅测量 `bsnn_run` 和 `bsnn_wait`，不计输入复制、显式内存同步及 CPU 前后处理。每轮执行 N 次并计算平均时延，取 3 轮平均时延的中位数。折算 FPS 为 1000 除以时延（毫秒）。

先独立探测两次调用的平均时延。低于 15 ms、15 至不足 80 ms、80 至不足 300 ms、300 ms 及以上分别使用 50、20、8、3 次。单包折算速率由工具使用未舍入时延计算。多包使用各段报告中的毫秒值相加。稳定性测试另行连续运行至少 5 秒，按执行状态统计调用次数。数字链接指向逐包报告。本次测试不验证精度。

| 模型 | 包数 | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `yolov8n-det` | 1 | 4.395 / 227.53 ([1](../benchmarks/a1000/yolov8n-det-a1000/performance.md)) | 2.335 / 428.25 ([1](../benchmarks/c1200/yolov8n-det-c1200/performance.md)) |
| `yolov8n-pose` | 1 | 4.416 / 226.46 ([1](../benchmarks/a1000/yolov8n-pose-a1000/performance.md)) | 2.286 / 437.40 ([1](../benchmarks/c1200/yolov8n-pose-c1200/performance.md)) |
| `yolov8n-seg` | 1 | 4.592 / 217.75 ([1](../benchmarks/a1000/yolov8n-seg-a1000/performance.md)) | 2.483 / 402.80 ([1](../benchmarks/c1200/yolov8n-seg-c1200/performance.md)) |

### 复测步骤

在目标板安装 g++（C++17）、libbsnnrt 和 libbsrpc 开发文件。从仓库根目录在 Bash 中执行，按板卡选择一个平台。

```bash
CHIP=c1200  # NX-5000-D016-M: c1200, NX-3000-D008-M: a1000
sh tools/bench/build.sh
for pkg in model/"$CHIP"/*/; do
    [ -f "$pkg/weights.bin" ] || continue
    printf "%s\n" "$pkg"
    sh tools/benchmark.sh "$pkg" || break
done
```

> 以下运行示例和历史测量仅作单独参考。精度数据沿用此前的评测结果，本轮仅测试性能。原示例采用单次样本中位数。原端到端值为预处理、run + wait 和后处理分项和，不含内部输入复制及显式同步。

本文档汇总了 BST ReLU 修改版 YOLOv8n（`yolov8n-det`、`yolov8n-seg`、`yolov8n-pose`）在 **NX-5000-D016-M** 与 **NX-3000-D008-M** 上的实测板端性能，以及 100 张独立 COCO `val2017` 图像上的 Float 与 INT8 量化精度对比。

## 1. 测试环境与评测协议

- **编译与量化工具链**：BSTNNX `8.3.1`（`commit de1720ad`，`accuracy_level: 1`，`last_conv_activation_perchannel: false`，50 张 640×640 Letterbox 预处理后的 COCO `val2017` 校准图）
- **NX-5000-D016-M**：`libbsnnrt.so v0.13.0`、`k-space bstnpu-v0.2.3`、`fw master-v8.0.0`
- **NX-3000-D008-M**：`libbsnnrt.so v0.13.0`、`k-space bstnpu-v0.1.5`、`fw master-v8.0.0`
- **性能测试口径**：
  - 使用 `bsnn_sample_internal` 在多帧队列模式下测量吞吐量，在单帧模式（`-p 1`）下测量时延，每种模式运行 50 次。
  - C++ `yolov8_bst_modified-{c1200,a1000}`：预热后使用板端单调时钟统计同步 `bsnn_run + bsnn_wait` 耗时（NX-5000-D016-M `-w 10 -n 50`，NX-3000-D008-M `-w 5 -n 20`）。
- **精度测试口径**：
  - **100 张独立 COCO `val2017` 评测图像**（与 50 张校准图像严格互斥）。
  - 对比 Float ONNX（`conversion/assets/<variant>/<variant>-bst.onnx`）与 Stage 300 量化 ONNX（`pure_onnx_quant_model.onnx`），预处理统一为 `640×640` Letterbox RGB（`scale=1/256`）。

---

## 2. Aura C1200 板端实测性能

| 模型 | 任务 | CMA 总内存 | `bsnn_sample` 队列 FPS | `bsnn_sample` `-p 1` FPS | C++ NPU 均值 / 中位数（ms） | C++ NPU 中位 FPS | 前/后处理（ms） | C++ 端到端均值（ms / FPS） | `bus.jpg` 检出数 |
|---|---|---:|---:|---:|---:|---:|---:|---:|:---:|
| `yolov8n-det` | 目标检测 | 10.58 MB | 447.54 | 307.08 | 2.398 / 2.393 | **417.80** | 1.716 / 0.946 | 5.060 / 197.63 | 6 |
| `yolov8n-seg` | 实例分割 | 10.89 MB | 418.72 | 306.58 | 2.550 / 2.547 | **392.62** | 1.689 / 0.944 | 5.182 / 192.96 | 7 |
| `yolov8n-pose` | 姿态估计 | 10.93 MB | 457.31 | 306.80 | 2.391 / 2.359 | **423.91** | 1.678 / 0.121 | 4.191 / 238.63 | 3 |

3 个 Python 示例（`pybsnn_demo.py`、`pybsnn_seg_demo.py`、`pybsnn_pose_demo.py`）均已在 NX-5000-D016-M 上验证通过（`7.759 ms` / 6 目标、`13.239 ms` / 7 目标、`7.009 ms` / 3 人体）。

---

## 3. Kalos A1000 板端实测性能

| 模型 | 任务 | CMA 总内存 | `bsnn_sample` 队列 FPS | `bsnn_sample` `-p 1` FPS | C++ NPU 均值 / 中位数（ms） | C++ NPU 中位 FPS | 前/后处理（ms） | C++ 端到端均值（ms / FPS） | `bus.jpg` 检出数 |
|---|---|---:|---:|---:|---:|---:|---:|---:|:---:|
| `yolov8n-det` | 目标检测 | 10.20 MB | 357.05 | 219.70 | 4.667 / 4.665 | **214.39** | 5.549 / 3.170 | 13.386 / 74.70 | 6 |
| `yolov8n-seg` | 实例分割 | 10.50 MB | 334.40 | 179.37 | 4.873 / 4.867 | **205.49** | 5.585 / 3.292 | 13.750 / 72.73 | 7 |
| `yolov8n-pose` | 姿态估计 | 10.51 MB | 347.21 | 217.01 | 4.686 / 4.682 | **213.58** | 5.467 / 0.436 | 10.589 / 94.44 | 3 |

3 个 Python 示例（`pybsnn_demo.py`、`pybsnn_seg_demo.py`、`pybsnn_pose_demo.py`）均已在 NX-3000-D008-M 上验证通过（`37.387 ms` / 6 目标、`67.883 ms` / 7 目标、`31.910 ms` / 3 人体）。

---

## 4. Float vs. 量化精度对比（100 张独立 COCO `val2017` 图像）

### 4.1 一级指标：输出张量数值一致性

| 模型 | 平均余弦相似度 | 平均 MSE | 平均 PSNR（dB） |
|---|---:|---:|---:|
| `yolov8n-det` | **0.9974** | 0.7852 | 35.26 |
| `yolov8n-seg` | **0.9759** | 0.3061 | 31.84 |
| `yolov8n-pose` | **0.9526** | 0.2408 | 32.75 |

### 4.2 二级指标：下游 COCO 任务指标

| 模型 | 指标 | Float ONNX | 量化 ONNX | 差值 |
|---|---|---:|---:|---:|
| `yolov8n-det` | Box `mAP50-95` | 0.3710 | 0.3709 | **-0.0001** |
| `yolov8n-det` | Box `mAP50` | 0.5244 | 0.5303 | **+0.0059** |
| `yolov8n-seg` | Box `mAP50-95` | 0.4006 | 0.3917 | -0.0089 |
| `yolov8n-seg` | Mask `mAP50-95` | 0.2818 | 0.2792 | **-0.0026** |
| `yolov8n-seg` | Mask `mAP50` | 0.5429 | 0.5089 | -0.0340 |
| `yolov8n-pose` | Box `mAP50-95` | 0.6981 | 0.6869 | -0.0113 |
| `yolov8n-pose` | Pose `mAP50-95` | 0.6362 | 0.5997 | **-0.0365** |
| `yolov8n-pose` | Pose `mAP50` | 0.8526 | 0.8372 | -0.0154 |

NX-3000-D008-M 与 NX-5000-D016-M 共享完全一致的 Stage 300/301 量化权重与数值指标。
