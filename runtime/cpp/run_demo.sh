#!/bin/sh
set -e

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$SCRIPT_DIR"

detect_platform() {
    if [ -n "${BST_PLATFORM:-}" ]; then
        echo "$BST_PLATFORM" | tr '[:upper:]' '[:lower:]'
        return
    fi
    _info=""
    for _f in /proc/device-tree/compatible /proc/device-tree/model /etc/os-release; do
        [ -r "$_f" ] && _info="$_info $(tr '\000' ' ' < "$_f" 2>/dev/null || true)"
    done
    _info="$_info $(uname -a 2>/dev/null || true)"
    case "$(printf '%s' "$_info" | tr '[:upper:]' '[:lower:]')" in
        *a1000*) echo "a1000" ;;
        *)       echo "c1200" ;;
    esac
}

PLATFORM=""
if [ "${1:-}" = "a1000" ] || [ "${1:-}" = "-A1000" ] || [ "${1:-}" = "-a1000" ]; then
    PLATFORM="a1000"; shift
elif [ "${1:-}" = "c1200" ] || [ "${1:-}" = "-C1200" ] || [ "${1:-}" = "-c1200" ]; then
    PLATFORM="c1200"; shift
else
    PLATFORM=$(detect_platform)
fi

BIN=""
for cand in \
    "$SCRIPT_DIR/../prebuild/yolov8_bst_modified-$PLATFORM" \
    "$SCRIPT_DIR/yolov8_bst_modified-$PLATFORM" \
    "$SCRIPT_DIR/build-$PLATFORM/yolov8_bst_modified"; do
    if [ -x "$cand" ]; then
        BIN="$cand"
        break
    fi
done
if [ -z "$BIN" ]; then
    echo "yolov8_bst_modified-$PLATFORM binary not found. Run ./build.sh $PLATFORM in SDK container first." >&2
    exit 1
fi

MODEL_ROOT="$SCRIPT_DIR/../../model/$PLATFORM"
IMG="$SCRIPT_DIR/../../test_data/bus.jpg"
mkdir -p "$SCRIPT_DIR/output"

echo "============== Running YOLOv8-BST Det (yolov8n-det, $PLATFORM) =============="
"$BIN" -i "$IMG" -m "$MODEL_ROOT/yolov8n-det-$PLATFORM" -o "$SCRIPT_DIR/output/bus_det.jpg" -t det -w 3 -n 10

echo "============== Running YOLOv8-BST Seg (yolov8n-seg, $PLATFORM) =============="
"$BIN" -i "$IMG" -m "$MODEL_ROOT/yolov8n-seg-$PLATFORM" -o "$SCRIPT_DIR/output/bus_seg.jpg" -t seg -w 3 -n 10

echo "============== Running YOLOv8-BST Pose (yolov8n-pose, $PLATFORM) =============="
"$BIN" -i "$IMG" -m "$MODEL_ROOT/yolov8n-pose-$PLATFORM" -o "$SCRIPT_DIR/output/bus_pose.jpg" -t pose -w 3 -n 10
