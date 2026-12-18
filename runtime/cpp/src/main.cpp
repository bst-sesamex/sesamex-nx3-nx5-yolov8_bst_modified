/*******************************************************************************
 * Copyright (c) 2026, Black Sesame Technologies Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 ******************************************************************************/
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <numeric>
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

#include "benchmark_timing.h"
#include "bsnn_model_load.h"
#include "image_process.h"

using namespace std;

static double median_val(std::vector<double> v) {
    if (v.empty()) return 0.0;
    std::sort(v.begin(), v.end());
    size_t n = v.size();
    return (n % 2 == 1) ? v[n / 2] : 0.5 * (v[n / 2 - 1] + v[n / 2]);
}

bsnn_ret_t run_inference(cv::Mat& img, BSNN_MODEL& bsnn_model, InferenceType infer_type,
                         bool fused_output, int warmup_iters, int bench_iters, bool quiet) {
    cv::Mat input_image;
    int orig_w = img.cols;
    int orig_h = img.rows;

    size_t input_img_len = 3 * IMG_HEIGHT * IMG_WIDTH;
    std::vector<uchar> input_buf(input_img_len);

    auto do_preprocess = [&]() {
        preprocess(img, input_image);
        for (int c = 0; c < 3; c++) {
            for (int i = 0; i < IMG_HEIGHT; i++) {
                for (int j = 0; j < IMG_WIDTH; j++) {
                    input_buf[c * IMG_HEIGHT * IMG_WIDTH + i * IMG_WIDTH + j] =
                        input_image.data[3 * (i * IMG_WIDTH + j) + c];
                }
            }
        }
    };

    // Warmup
    do_preprocess();
    for (int w = 0; w < warmup_iters; ++w) {
        if (!bsnn_model.Run(input_buf.data(), input_img_len)) {
            return BSNN_ERR_FAIL;
        }
        bsnn_model.ReleaseOutputBuffer();
    }

    // Timed iterations
    std::vector<double> prep_ms_list, npu_ms_list, post_ms_list, e2e_ms_list;
    prep_ms_list.reserve(bench_iters);
    npu_ms_list.reserve(bench_iters);
    post_ms_list.reserve(bench_iters);
    e2e_ms_list.reserve(bench_iters);

    std::vector<ObjInfo> result;
    for (int it = 0; it < bench_iters; ++it) {
        auto t0 = std::chrono::steady_clock::now();
        do_preprocess();
        auto t1 = std::chrono::steady_clock::now();

        if (!bsnn_model.Run(input_buf.data(), input_img_len)) {
            return BSNN_ERR_FAIL;
        }
        double npu_ms = static_cast<double>(bsnn_model.LastInferUs()) / 1000.0;

        auto t2 = std::chrono::steady_clock::now();
        result.clear();
        yolov8_postprocess(bsnn_model, result, fused_output, infer_type);
        auto t3 = std::chrono::steady_clock::now();

        double prep_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        double post_ms = std::chrono::duration<double, std::milli>(t3 - t2).count();
        double e2e_ms = prep_ms + npu_ms + post_ms;

        prep_ms_list.push_back(prep_ms);
        npu_ms_list.push_back(npu_ms);
        post_ms_list.push_back(post_ms);
        e2e_ms_list.push_back(e2e_ms);

        if (it + 1 < bench_iters) {
            bsnn_model.ReleaseOutputBuffer();
        }
    }

    double prep_mean = std::accumulate(prep_ms_list.begin(), prep_ms_list.end(), 0.0) / prep_ms_list.size();
    double npu_mean = std::accumulate(npu_ms_list.begin(), npu_ms_list.end(), 0.0) / npu_ms_list.size();
    double npu_med = median_val(npu_ms_list);
    double post_mean = std::accumulate(post_ms_list.begin(), post_ms_list.end(), 0.0) / post_ms_list.size();
    double e2e_mean = std::accumulate(e2e_ms_list.begin(), e2e_ms_list.end(), 0.0) / e2e_ms_list.size();

    printf("-> preprocess mean : %.3f ms\n", prep_mean);
    printf("-> %s engine NPU mean: %.3f ms (%.2f FPS) | median: %.3f ms (%.2f FPS) [w=%d, n=%d]\n",
           bsnn_model.engine_label(),
           npu_mean, npu_mean > 0 ? 1000.0 / npu_mean : 0.0,
           npu_med, npu_med > 0 ? 1000.0 / npu_med : 0.0,
           warmup_iters, bench_iters);
    printf("-> postprocess mean: %.3f ms\n", post_mean);
    printf("-> E2E mean        : %.3f ms (%.2f FPS)\n",
           e2e_mean, e2e_mean > 0 ? 1000.0 / e2e_mean : 0.0);
    cout << "-> The number of objects detected: " << result.size() << endl;

    if (!quiet) {
        for (size_t i = 0; i < result.size(); i++) {
            printf("   [%zu] class=%d  score=%.4f  bbox=(%.1f, %.1f, %.1f, %.1f)\n",
                   i, result[i].classId, result[i].score,
                   result[i].x1, result[i].y1, result[i].x2, result[i].y2);
        }
    }

    if (infer_type == INFER_SEG) {
        cv::Mat proto;
        int proto_w = 0, proto_h = 0;
        if (build_proto(bsnn_model, 6, proto, proto_w, proto_h)) {
            draw_seg(img, result, proto, proto_w, proto_h, orig_w, orig_h);
        }
        draw_bboxes(img, result);
    } else if (infer_type == INFER_POSE) {
        draw_pose(img, result, orig_w, orig_h);
    } else {
        draw_bboxes(img, result);
    }

    bsnn_model.ReleaseOutputBuffer();
    return BSNN_SUCC;
}

int main(int argc, char* argv[]) {
    std::string in_image_path = "./input.jpg";
    std::string bsnn_model_path = "./model";
    std::string out_image_path = "./inferresult.jpg";
    std::string infer_flag = "det";
    InferenceType infer_type = INFER_DET;
    bool fused_output = true;
    int warmup_iters = 1;
    int bench_iters = 1;
    bool quiet = false;
    const char* engine_cli = nullptr;

    for (int i = 1; i < argc; i++) {
        if (bst_bsnn::parse_engine_cli(argc, argv, i, &engine_cli)) {
            continue;
        } else if (strcmp(argv[i], "-i") == 0 && i + 1 < argc) {
            in_image_path = argv[++i];
        } else if (strcmp(argv[i], "-m") == 0 && i + 1 < argc) {
            bsnn_model_path = argv[++i];
        } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            out_image_path = argv[++i];
        } else if ((strcmp(argv[i], "-t") == 0 || strcmp(argv[i], "--type") == 0) && i + 1 < argc) {
            infer_flag = argv[++i];
        } else if (strcmp(argv[i], "-w") == 0 && i + 1 < argc) {
            warmup_iters = std::max(0, std::atoi(argv[++i]));
        } else if (strcmp(argv[i], "-n") == 0 && i + 1 < argc) {
            bench_iters = std::max(1, std::atoi(argv[++i]));
        } else if (strcmp(argv[i], "-q") == 0) {
            quiet = true;
        }
    }

    if (infer_flag == "seg" || infer_flag == "SEG") {
        infer_type = INFER_SEG;
    } else if (infer_flag == "pose" || infer_flag == "POSE") {
        infer_type = INFER_POSE;
    } else {
        infer_type = INFER_DET;
        infer_flag = "det";
    }

    const auto target_engine = bst_bsnn::resolve_target_engine(engine_cli);
    BSNN_MODEL bsnn_model(bsnn_model_path, 1, target_engine);
    if (!bsnn_model.model_init_succ_) {
        cerr << "Error: Model initialization failed" << endl;
        return -1;
    }

    cv::Mat img = cv::imread(in_image_path);
    if (img.empty()) {
        printf("Error: Could not read image %s\n", in_image_path.c_str());
        return -1;
    }

    bsnn_ret_t ret = run_inference(img, bsnn_model, infer_type, fused_output, warmup_iters, bench_iters, quiet);
    if (ret != BSNN_SUCC) {
        cerr << "Error: Program execution failed with code " << ret << endl;
        return -1;
    }

    if (!out_image_path.empty()) {
        cv::imwrite(out_image_path, img);
        cout << "-> Saved result to: " << out_image_path << endl;
    }

    printf("SUCCESS\n");
    return 0;
}
