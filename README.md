# PixelNet

PixelNet 是一个基于 Android 的图像处理/分类应用，集成了 NCNN 和 OpenCV 移动端推理库，支持多平台（arm64-v8a、armeabi-v7a、x86、x86_64、riscv64）模型推理。

## 项目演示

![DetecSee 演示视频](https://github.com/user-attachments/assets/c0e7e828-c4da-43fc-b28d-f56b72e8ed87)

## 目录结构

```
app/
  ├── build.gradle.kts                # App 模块 Gradle 配置
  ├── proguard-rules.pro              # 混淆规则
  └── src/
      ├── main/
      │   ├── AndroidManifest.xml     # Android 清单文件
      │   ├── assets/                 # 资源文件（模型、标签等）
      │   ├── java/                   # Java 源码
      │   ├── jni/                    # C/C++ 源码与第三方库
      │   └── res/                    # 资源文件（布局、图片等）
      ├── androidTest/                # Android 仪器化测试
      └── test/                       # 单元测试
build.gradle.kts                      # 项目根 Gradle 配置
gradle/                               # Gradle Wrapper 配置
README.md                             # 项目说明文件
settings.gradle.kts                   # Gradle 设置
```

## 主要功能

- 基于 NCNN 的深度学习模型推理（如 ResNet50）
- 集成 OpenCV 进行图像处理
- 支持多种 Android 架构
- 简单的相机界面和图片分类演示

## 依赖

- [NCNN](https://github.com/Tencent/ncnn)（已集成在 `app/src/main/jni/ncnn-20250503-android-vulkan-shared/`）
- [OpenCV-Mobile 4.9.0](https://github.com/opencv/opencv)（已集成在 `app/src/main/jni/opencv-mobile-4.9.0-android/`）

## 快速开始

1. **环境准备**
- 安装 Android Studio
- 配置 NDK 和 CMake

2. **克隆项目**
   ```bash
   git clone https://github.com/zhsugar/PixelNet.git
   cd PixelNet
   ```

3. **用 Android Studio 打开项目**

4. **模型与标签**
   - 模型文件：`app/src/main/assets/resnet50_opt.bin`、`resnet50_opt.param`
   - 标签文件：`app/src/main/assets/label_cn.txt`

5. **编译并运行**
   - 连接 Android 设备或启动模拟器
   - 点击运行按钮

## 主要代码说明

- `MainActivity.java`：主界面与相机交互逻辑
- `ResNetNcnn.java`：模型推理相关 Java 封装
- `resnet50ncnn_jni.cpp`：JNI 层，调用 NCNN C++ 接口
- `CMakeLists.txt`：JNI C++ 代码的 CMake 构建脚本

## 架构支持

- arm64-v8a
- armeabi-v7a
- x86
- x86_64
- riscv64

## 贡献指南

欢迎提交 Issue 和 Pull Request 来帮助改进 DetecSee！

