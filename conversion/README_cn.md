[English](./README.md) | 简体中文

# YOLOv8（BST ReLU 修改版）模型转换指南

多尺度头采用 `[1,C,H,W]`，三个 `H×W` 分别为 80×80、40×40、20×20。分割原型为 `[1,32,160,160]`。

面向 **黑芝麻智能 Kalos A1000（`A1000B0`）** 与 **Aura C1200（`C1200`）** 平台的 BST ReLU 修改版 YOLOv8n（`yolov8n-det`、`yolov8n-seg`、`yolov8n-pose`）量化与编译指南（工具链：**BSTNNX 8.3.1**）。

## 1. 相对官方 YOLOv8 的关键结构改造

相比官方 Ultralytics YOLOv8（SiLU 激活 + 融合 DFL 解码输出头）：
1. **ReLU 激活替换**：将全部 `SiLU`（`Sigmoid` + `Mul`）替换为 `ReLU`，使 NPU MACA 硬件能够直接融合 `Conv + ReLU`，无需回退至 EDP/DDR（`has_edp_gemm: false`）。
2. **原始多尺度特征图输出**：将 DFL 解码、Anchor 网格生成与 NMS 剥离至 CPU 后处理，NPU 直接输出静态多尺度特征图（`80×80`、`40×40`、`20×20`）。

## 2. 内置模型资产与输出协议

| 变体 | ONNX 资产 | 输入（`NCHW`） | 输出张量 |
|---|---|---|---|
| `yolov8n-det` | [yolov8n-det-bst.onnx](./assets/yolov8n-det/yolov8n-det-bst.onnx) | `images` `[1, 3, 640, 640]` | 3 个融合检测头 `[1, 144, H, W]`（`64 DFL + 80 cls`） |
| `yolov8n-seg` | [yolov8n-seg-bst.onnx](./assets/yolov8n-seg/yolov8n-seg-bst.onnx) | `images` `[1, 3, 640, 640]` | 3 个检测头 `[1, 144, H, W]`、3 个掩码系数 `[1, 32, H, W]`、1 个原型 `[1, 32, 160, 160]` |
| `yolov8n-pose` | [yolov8n-pose-bst.onnx](./assets/yolov8n-pose/yolov8n-pose-bst.onnx) | `images` `[1, 3, 640, 640]` | 3 个检测头 `[1, 65, H, W]`（`64 DFL + 1 cls`）、3 个关键点头 `[1, 51, H, W]`（`17×3`） |

## 3. 校准数据准备

在 `./calibration_images/coco_val/` 下准备 50 张 COCO `val2017` 代表性图像并预先 Letterbox 缩放填充至 `640×640`（填充值 `114`，BGR 格式），确保 `image_folder_data_reader` 的输入与板端 Python/C++ 预处理（`BGR → RGB`、`mean=[0,0,0]`、`scale=[1/256, 1/256, 1/256]`）逐像素一致。

## 4. 量化与编译（`bstnnx_run` 8.3.1）

在 `bsnn_tools:8.3.1` Docker 容器中进入 `conversion/` 目录执行：

```bash
# Aura C1200
bstnnx_run --config ./configs/c1200/yolov8n-det_c1200.yaml --result_dir ./output/yolov8n-det-c1200
bstnnx_run --config ./configs/c1200/yolov8n-seg_c1200.yaml --result_dir ./output/yolov8n-seg-c1200
bstnnx_run --config ./configs/c1200/yolov8n-pose_c1200.yaml --result_dir ./output/yolov8n-pose-c1200

# Kalos A1000
bstnnx_run --config ./configs/a1000/yolov8n-det_a1000.yaml --result_dir ./output/yolov8n-det-a1000
bstnnx_run --config ./configs/a1000/yolov8n-seg_a1000.yaml --result_dir ./output/yolov8n-seg-a1000
bstnnx_run --config ./configs/a1000/yolov8n-pose_a1000.yaml --result_dir ./output/yolov8n-pose-a1000
```

### 配置文件索引

| 变体 | Kalos A1000（`A1000B0`） | Aura C1200（`C1200`） |
|---|---|---|
| `yolov8n-det` | [yolov8n-det_a1000.yaml](./configs/a1000/yolov8n-det_a1000.yaml) | [yolov8n-det_c1200.yaml](./configs/c1200/yolov8n-det_c1200.yaml) |
| `yolov8n-seg` | [yolov8n-seg_a1000.yaml](./configs/a1000/yolov8n-seg_a1000.yaml) | [yolov8n-seg_c1200.yaml](./configs/c1200/yolov8n-seg_c1200.yaml) |
| `yolov8n-pose` | [yolov8n-pose_a1000.yaml](./configs/a1000/yolov8n-pose_a1000.yaml) | [yolov8n-pose_c1200.yaml](./configs/c1200/yolov8n-pose_c1200.yaml) |
