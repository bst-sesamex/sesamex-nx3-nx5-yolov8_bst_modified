[English](./README.md) | 简体中文

# YOLOv8（BST ReLU 修改版）C++ 运行时

主机编译请使用目标平台配套的 SDK 容器。以下各平台示例独立执行。在新终端中从仓库根目录开始，按目标平台加载一个 SDK 环境。

面向 **黑芝麻智能 Kalos A1000（NX-3000）** 与 **Aura C1200（NX-5000）** 的 BST ReLU 修改版 YOLOv8n（`yolov8n-det`、`yolov8n-seg`、`yolov8n-pose`）独立 C++ 推理与基准测试运行时。

## 1. 交叉编译

在对应平台的 SDK 容器中执行交叉编译（`../prebuild/` 下已包含验证通过的 AArch64 预编译产物）：

```bash
# Aura C1200（在 C1200 SDK 容器中运行）
./build.sh c1200
# -> ../prebuild/yolov8_bst_modified-c1200

# Kalos A1000（在 A1000 SDK 容器中运行）
./build.sh a1000
# -> ../prebuild/yolov8_bst_modified-a1000
```

## 2. 板端运行

```bash
# 自动识别平台（也可显式指定 -C1200 或 -A1000）
./run_demo.sh -C1200
./run_demo.sh -A1000
```

### 直接调用二进制

```bash
../prebuild/yolov8_bst_modified-c1200 \
  -i ../../test_data/bus.jpg \
  -m ../../model/c1200/yolov8n-det-c1200 \
  -o output/bus_det.jpg \
  -t det -w 10 -n 50
```

| 参数 | 说明 | 默认值 |
|---|---|---|
| `-i` | 输入图像路径 | `./input.jpg` |
| `-m` | 包含 `.meta` 的模型目录 | `./model` |
| `-o` | 输出可视化图像路径 | `./inferresult.jpg` |
| `-t` / `--type` | 任务类型：`det`、`seg` 或 `pose` | `det` |
| `-w` | 预热次数 | `1` |
| `-n` | 计时迭代次数 | `1` |
| `-e` / `--engine` | 目标引擎：`auto`、`top` 或 `lite` | `auto` |
| `-q` | 静默模式（不打印逐框信息） | 关闭 |
