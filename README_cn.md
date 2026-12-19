[English](./README.md) | 简体中文

# YOLOv8（BST ReLU 修改版）

适用平台为 **NX-3000-D008-M** 和 **NX-5000-D016-M**。

高帧率 BST ReLU 修改版 YOLOv8n（`yolov8n-det`、`yolov8n-seg`、`yolov8n-pose`）完整部署包：包含 BSTNNX 8.3.1 量化模型包、独立 Python/C++ 运行时、量化配置文件以及实测板端基准与精度报告。

## 概述

- **支持任务**：目标检测（`det`）、实例分割（`seg`）、姿态估计（`pose`）
- BST 版将 SiLU 替换为 ReLU，输出多尺度原始检测头，DFL 解码与 NMS 在 CPU 执行。mAP50-95 差值（量化值减去浮点值）分别为检测 −0.0001、掩码 −0.0026、姿态 −0.0365。
- **上游仓库**：ultralytics/ultralytics（AGPL-3.0）— https://github.com/ultralytics/ultralytics

## NPU 推理基准

每个模型包使用随机输入，batch 为 1。首次预热后，在板端用单调时钟仅测量 `bsnn_run` 和 `bsnn_wait`，不计输入复制、显式内存同步及 CPU 前后处理。每轮执行 N 次并计算平均时延，取 3 轮平均时延的中位数。折算 FPS 为 1000 除以时延（毫秒）。

| 模型 | 包数 | NX-3000-D008-M (ms / FPS) | NX-5000-D016-M (ms / FPS) |
|---|---:|---:|---:|
| `yolov8n-det` | 1 | 4.395 / 227.53 ([1](benchmarks/a1000/yolov8n-det-a1000/performance.md)) | 2.335 / 428.25 ([1](benchmarks/c1200/yolov8n-det-c1200/performance.md)) |
| `yolov8n-pose` | 1 | 4.416 / 226.46 ([1](benchmarks/a1000/yolov8n-pose-a1000/performance.md)) | 2.286 / 437.40 ([1](benchmarks/c1200/yolov8n-pose-c1200/performance.md)) |
| `yolov8n-seg` | 1 | 4.592 / 217.75 ([1](benchmarks/a1000/yolov8n-seg-a1000/performance.md)) | 2.483 / 402.80 ([1](benchmarks/c1200/yolov8n-seg-c1200/performance.md)) |

数字链接为逐包报告。详见 [测试环境和复测命令](./evaluator/README_cn.md)。

以下运行示例和历史测量仅作单独参考。精度数据沿用此前的评测结果，本轮仅测试性能。原示例采用单次样本中位数。原端到端值为预处理、run + wait 和后处理分项和，不含内部输入复制及显式同步。

## 支持模型与任务精度

| 模型 | 输入尺寸 | 任务 | 量化 vs. Float mAP50-95 |
| --- | --- | --- | ---: |
| `yolov8n-det` | `640×640` | 目标检测 | `0.3709` vs `0.3710` |
| `yolov8n-seg` | `640×640` | 实例分割 | Mask `0.2792` vs `0.2818` |
| `yolov8n-pose` | `640×640` | 姿态估计 | Pose `0.5997` vs `0.6362` |

完整 `bsnn_sample_internal`、C++ 端到端耗时、Python 运行时与 COCO 精度数据详见 [evaluator/README_cn.md](./evaluator/README_cn.md)。

## 目录结构

```text
sesamex-nx3-nx5-yolov8_bst_modified/
├── LICENSE                         # MIT 许可证
├── manifest.yaml                   # 包元数据清单
├── README.md / README_cn.md        # 中英双语说明
├── conversion/                     # ONNX 资产与 BSTNNX 8.3.1 NX-3000-D008-M/NX-5000-D016-M 量化配置
├── evaluator/                      # 板端实测基准与 COCO 精度报告
├── model/                          # a1000/ 与 c1200/ 5 文件 INT8 模型包
├── runtime/
│   ├── cpp/                        # 独立 C++ 源码、CMakeLists.txt、build.sh、run_demo.sh
│   ├── prebuild/                   # 已验证的 AArch64 预编译二进制（-a1000、-c1200）
│   └── python/                     # 独立 PyBSNN 示例（det/seg/pose）
└── test_data/                      # 示例输入图与板端实测输出图
```

## 快速开始

将完整仓库复制到目标板并保留目录结构和执行权限。NX-3000-D008-M 使用 `a1000`，NX-5000-D016-M 使用 `c1200`。板端需安装 libbsnnrt 0.13.0。Python 示例还需要与系统镜像匹配的 PyBSNN、NumPy 和 OpenCV。以下命令在板端仓库根目录分别执行，任选所需示例。

### Python

```bash
(cd runtime/python && python3 pybsnn_demo.py)
(cd runtime/python && python3 pybsnn_seg_demo.py)
(cd runtime/python && python3 pybsnn_pose_demo.py)
```

### C++

使用随附的预编译程序即可跳过编译。启动脚本根据板卡选择模型。

```bash
(cd runtime/cpp && bash run_demo.sh)
```

### 可选的主机交叉编译

在目标板配套的 SDK 容器内，从仓库根目录选择对应平台的一条命令。

```bash
# NX-5000-D016-M
(cd runtime/cpp && source /opt/bstos/c1200-jammy-arm64-sdk/environment-setup-sdk && bash build.sh c1200)
# NX-3000-D008-M
(cd runtime/cpp && source /opt/bstos/a1000b-jammy-arm64-sdk/environment-setup-sdk && bash build.sh a1000)
```

将生成的 `runtime/prebuild/` 中对应平台的程序随仓库部署到板端，保留 `model/`、`test_data/` 和运行时依赖，再执行上面的 C++ 示例。

交叉编译说明见 [runtime/cpp/README_cn.md](./runtime/cpp/README_cn.md)，量化编译说明见 [conversion/README_cn.md](./conversion/README_cn.md)。
