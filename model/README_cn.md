[English](./README.md) | 简体中文

# YOLOv8（BST ReLU 修改版）模型包清单

本版 [统一测速结果](../README_cn.md) 与 [分包计时方法](../evaluator/README_cn.md) 使用同一测试流程。以下运行示例和历史测量仅作单独参考。精度数据沿用此前的评测结果，本轮仅测试性能。原示例采用单次样本中位数。原端到端值为预处理、run + wait 和后处理分项和，不含内部输入复制及显式同步。

面向 **Aura C1200（`C1200`）** 与 **Kalos A1000（`A1000B0`）** 的 BSTNNX 8.3.1 INT8 预编译模型包。所有模型包均采用标准 5 文件结构（`weights.bin`、`<variant>.meta`、`<variant>.sdag.bin`、`<variant>.ModelGraph.bin`、`<variant>.ModelGraph.bin.txt`）。

## 1. 目录结构

```text
model/
├── a1000/
│   ├── yolov8n-det-a1000/     # 5 文件模型包（weights.bin、.meta、.sdag.bin、.ModelGraph.bin、.ModelGraph.bin.txt）
│   ├── yolov8n-seg-a1000/
│   └── yolov8n-pose-a1000/
└── c1200/
    ├── yolov8n-det-c1200/
    ├── yolov8n-seg-c1200/
    └── yolov8n-pose-c1200/
```

## 2. Aura C1200（`C1200`）模型包与性能

| 模型包 | 输入格式 | 权重大小 | CMA 总内存 | `bsnn_sample` 队列 FPS | `bsnn_sample` `-p 1` FPS | C++ NPU 中位耗时（ms / FPS） |
|---|---|---:|---:|---:|---:|---:|
| `yolov8n-det-c1200` | `3×640×640` RGB888P | 3.06 MB | 10.58 MB | 447.54 | 307.08 | 2.393 ms（**417.80**） |
| `yolov8n-seg-c1200` | `3×640×640` RGB888P | 3.31 MB | 10.89 MB | 418.72 | 306.58 | 2.547 ms（**392.62**） |
| `yolov8n-pose-c1200` | `3×640×640` RGB888P | 3.28 MB | 10.93 MB | 457.31 | 306.80 | 2.359 ms（**423.91**） |

## 3. Kalos A1000（`A1000B0`）模型包与性能

| 模型包 | 输入格式 | 权重大小 | CMA 总内存 | `bsnn_sample` 队列 FPS | `bsnn_sample` `-p 1` FPS | C++ NPU 中位耗时（ms / FPS） |
|---|---|---:|---:|---:|---:|---:|
| `yolov8n-det-a1000` | `3×640×640` RGB888P | 3.06 MB | 10.20 MB | 357.05 | 219.70 | 4.665 ms（**214.39**） |
| `yolov8n-seg-a1000` | `3×640×640` RGB888P | 3.31 MB | 10.50 MB | 334.40 | 179.37 | 4.867 ms（**205.49**） |
| `yolov8n-pose-a1000` | `3×640×640` RGB888P | 3.28 MB | 10.51 MB | 347.21 | 217.01 | 4.682 ms（**213.58**） |
