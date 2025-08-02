// -------------------------------------------------------------------------------------------------
#include <jni.h>
#include <android/bitmap.h>
#include <android/asset_manager_jni.h>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include "net.h"

// 类别名称存储
static std::vector<std::string> class_names;
static ncnn::Net* net = nullptr;

// 从assets目录加载类别名称文件
static bool load_class_names(AAssetManager* mgr) {
    AAsset* asset = AAssetManager_open(mgr, "label_cn.txt", AASSET_MODE_BUFFER);
    if (!asset) {
        return false;
    }

    // 获取文件大小
    size_t size = AAsset_getLength(asset);
    char* buffer = new char[size + 1];
    AAsset_read(asset, buffer, size);
    buffer[size] = 0;
    AAsset_close(asset);

    // 解析类别名称
    class_names.clear();
    char* line = strtok(buffer, "\n");
    while (line) {
        class_names.push_back(std::string(line));
        line = strtok(nullptr, "\n");
    }

    delete[] buffer;
    return !class_names.empty();
}

extern "C"
JNIEXPORT jint JNICALL
Java_sugar_me_pixelnet_ResNetNcnn_loadModel(JNIEnv* env, jobject thiz, jobject assetManager) {
    if (net) return 0; // 已加载

    AAssetManager* mgr = AAssetManager_fromJava(env, assetManager);

    // 加载类别名称
    if (!load_class_names(mgr)) {
        return -1; // 加载类别名称失败
    }

    // 加载模型
    net = new ncnn::Net();
    int ret = net->load_param(mgr, "resnet50_opt.param");
    if (ret != 0) {
        delete net;
        net = nullptr;
        return -2; // 加载参数文件失败
    }

    ret = net->load_model(mgr, "resnet50_opt.bin");
    if (ret != 0) {
        delete net;
        net = nullptr;
        return -3; // 加载模型文件失败
    }

    return 0;
}

extern "C"
JNIEXPORT void JNICALL
Java_sugar_me_pixelnet_ResNetNcnn_releaseModel(JNIEnv* env, jobject thiz) {
    if (net) {
        net->clear();
        delete net;
        net = nullptr;
    }
    class_names.clear();
}

extern "C"
JNIEXPORT jstring JNICALL
Java_sugar_me_pixelnet_ResNetNcnn_classify(JNIEnv* env, jobject thiz, jobject bitmap) {
    if (!net) return env->NewStringUTF("模型未加载");
    if (class_names.empty()) return env->NewStringUTF("类别名称未加载");

    AndroidBitmapInfo info;
    void* pixels;
    AndroidBitmap_getInfo(env, bitmap, &info);
    AndroidBitmap_lockPixels(env, bitmap, &pixels);

    ncnn::Mat in = ncnn::Mat::from_pixels_resize((const unsigned char*)pixels, ncnn::Mat::PIXEL_RGBA2RGB, info.width, info.height, 224, 224);
    AndroidBitmap_unlockPixels(env, bitmap);

    // ImageNet预处理参数
    const float mean_vals[3] = {0.485f * 255.f, 0.456f * 255.f, 0.406f * 255.f};
    const float norm_vals[3] = {1/0.229f/255.f, 1/0.224f/255.f, 1/0.225f/255.f};
    in.substract_mean_normalize(mean_vals, norm_vals);

    ncnn::Extractor ex = net->create_extractor();
    ex.input("input", in);
    ncnn::Mat out;
    ex.extract("output", out);

    // softmax
    std::vector<float> scores(out.w);
    float sum = 0.f;
    for (int i = 0; i < out.w; i++) {
        scores[i] = std::exp(out[i]);
        sum += scores[i];
    }
    for (int i = 0; i < out.w; i++) {
        scores[i] /= sum;
    }

    // 找出前5个最可能的类别
    std::vector<std::pair<float, int>> vec;
    for (int i = 0; i < out.w; i++) {
        vec.push_back(std::make_pair(scores[i], i));
    }
    std::partial_sort(vec.begin(), vec.begin() + 5, vec.end(),
                      [](const std::pair<float, int>& a, const std::pair<float, int>& b) {
                          return a.first > b.first;
                      });

    // 格式化结果
    std::string result;
    for (int i = 0; i < 5 && i < vec.size(); i++) {
        int idx = vec[i].second;
        float prob = vec[i].first;

        char temp[256];
        if (idx < class_names.size()) {
            snprintf(temp, sizeof(temp), "%s (%.1f%%)\n", class_names[idx].c_str(), prob * 100.0f);
        } else {
            snprintf(temp, sizeof(temp), "类别%d (%.1f%%)\n", idx, prob * 100.0f);
        }
        result += temp;
    }

    return env->NewStringUTF(result.c_str());
}