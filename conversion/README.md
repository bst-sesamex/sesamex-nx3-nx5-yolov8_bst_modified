English | [简体中文](./README_cn.md)

# YOLOv8 (BST ReLU Modified) Model Conversion

Multi-scale heads use `[1,C,H,W]` with spatial sizes 80×80, 40×40 and 20×20. The mask prototype has shape `[1,32,160,160]`.

Quantization and compilation guide for BST ReLU-modified YOLOv8n (`yolov8n-det`, `yolov8n-seg`, `yolov8n-pose`) targeting **Black Sesame Kalos A1000 (`A1000B0`)** and **Aura C1200 (`C1200`)** with **BSTNNX 8.3.1**.

## 1. Key Architectural Modifications vs Official YOLOv8

Compared to official Ultralytics YOLOv8 (SiLU activations + fused DFL decode head):
1. **ReLU Activation Substitution**: All `SiLU` (`Sigmoid` + `Mul`) layers are replaced with `ReLU` so the NPU MACA hardware fuses `Conv + ReLU` without spilling to EDP/DDR (`has_edp_gemm: false`).
2. **Raw Multi-Scale Head Outputs**: DFL decoding, anchor-grid generation, and NMS are moved to CPU post-processing, exporting clean static multi-scale feature maps (`80×80`, `40×40`, `20×20`).

## 2. Included Assets & Output Protocol

| Variant | ONNX Asset | Input (`NCHW`) | Output Tensors |
|---|---|---|---|
| `yolov8n-det` | [yolov8n-det-bst.onnx](./assets/yolov8n-det/yolov8n-det-bst.onnx) | `images` `[1, 3, 640, 640]` | 3 fused heads `[1, 144, H, W]` (`64 DFL + 80 cls`) |
| `yolov8n-seg` | [yolov8n-seg-bst.onnx](./assets/yolov8n-seg/yolov8n-seg-bst.onnx) | `images` `[1, 3, 640, 640]` | 3 det `[1, 144, H, W]`, 3 coeff `[1, 32, H, W]`, 1 proto `[1, 32, 160, 160]` |
| `yolov8n-pose` | [yolov8n-pose-bst.onnx](./assets/yolov8n-pose/yolov8n-pose-bst.onnx) | `images` `[1, 3, 640, 640]` | 3 det `[1, 65, H, W]` (`64 DFL + 1 cls`), 3 pose `[1, 51, H, W]` (`17×3`) |

## 3. Calibration Data Preparation

Prepare 50 representative COCO `val2017` images letterboxed to `640×640` (pad value `114`, BGR) under `./calibration_images/coco_val/` so `image_folder_data_reader` matches the Python and C++ board preprocessing (`BGR → RGB`, `mean=[0,0,0]`, `scale=[1/256, 1/256, 1/256]`) pixel-for-pixel.

## 4. Quantization & Compilation (`bstnnx_run` 8.3.1)

Run inside the `bsnn_tools:8.3.1` Docker container from the `conversion/` directory:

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

### Configuration Index

| Variant | Kalos A1000 (`A1000B0`) | Aura C1200 (`C1200`) |
|---|---|---|
| `yolov8n-det` | [yolov8n-det_a1000.yaml](./configs/a1000/yolov8n-det_a1000.yaml) | [yolov8n-det_c1200.yaml](./configs/c1200/yolov8n-det_c1200.yaml) |
| `yolov8n-seg` | [yolov8n-seg_a1000.yaml](./configs/a1000/yolov8n-seg_a1000.yaml) | [yolov8n-seg_c1200.yaml](./configs/c1200/yolov8n-seg_c1200.yaml) |
| `yolov8n-pose` | [yolov8n-pose_a1000.yaml](./configs/a1000/yolov8n-pose_a1000.yaml) | [yolov8n-pose_c1200.yaml](./configs/c1200/yolov8n-pose_c1200.yaml) |
