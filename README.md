# Simple3DViewer

> 🎮 Qt + OpenGL 3D 模型查看器 · Assimp 模型加载 · 交互式旋转 / 缩放 / 光照调节

![Build](https://img.shields.io/badge/build-ready-brightgreen) ![CMake](https://img.shields.io/badge/CMake-3.20%2B-blue) ![Qt](https://img.shields.io/badge/Qt-6.5%2B-lightgrey)

一个基于 Qt6 和 OpenGL 的轻量级 3D 模型查看器，适合作为个人作品集和渲染学习项目。

## 功能特性

- ✅ 支持多种 3D 模型格式（通过 Assimp 库）
- ✅ 交互式视角控制（旋转、平移、缩放）
- ✅ 模型颜色自定义
- ✅ 线框/填充渲染模式切换
- ✅ 光照强度调节
- ✅ 环境光颜色设置
- ✅ 网格辅助显示

## 技术栈

- **框架**: Qt 6.5+ (Widgets, OpenGL, OpenGLWidgets)
- **渲染**: OpenGL 3.3+
- **数学库**: GLM
- **模型加载**: Assimp
- **构建工具**: CMake 3.20+

## 项目结构

```
Simple3DViewer/
├── src/
│   ├── main.cpp                 # 入口文件
│   ├── ui/                      # 界面组件
│   │   ├── MainWindow.h/cpp     # 主窗口
│   │   └── ControlPanel.h/cpp   # 控制面板
│   ├── render/                  # 渲染模块
│   │   ├── ModelViewerWidget.h/cpp  # 3D 视图组件
│   │   ├── Camera.h/cpp         # 相机控制
│   │   ├── Grid.h/cpp           # 网格绘制
│   │   └── Shader.h/cpp         # 着色器管理
│   ├── model/                   # 模型数据
│   │   ├── Model.h/cpp          # 模型加载
│   │   ├── Mesh.h/cpp           # 网格数据
│   │   └── Vertex.h             # 顶点定义
│   └── third_party/             # 第三方依赖
│       └── glad/                # OpenGL 加载器
└── CMakeLists.txt               # CMake 配置
```

## 构建指南

### 环境要求

- CMake 3.20+
- Qt 6.5+ (需安装 Widgets, OpenGL, OpenGLWidgets 组件)
- 支持 C++17 的编译器（MSVC 2019+, GCC 8+, Clang 9+）

### 构建步骤

#### Windows (MSVC)

```bash
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022" -DCMAKE_PREFIX_PATH=<Qt安装路径>/6.5.0/msvc2019_64
cmake --build . --config Release
```

#### Linux

```bash
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH=<Qt安装路径>/6.5.0/gcc_64
make -j$(nproc)
```

#### macOS

```bash
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH=<Qt安装路径>/6.5.0/clang_64
make -j$(sysctl -n hw.ncpu)
```

### 依赖获取

项目会自动处理第三方依赖：

- **glm**: 如果系统未安装，会自动从 GitHub 下载
- **assimp**: 如果系统未安装，会自动从 GitHub 下载

可通过以下选项控制：

```bash
cmake .. -DSIMPLE3DVIEWER_FETCH_DEPS=OFF  # 禁用自动下载
```

## 使用说明

### 运行程序

构建完成后，在 `build/bin` 目录下找到可执行文件并运行。

### 操作指南

| 操作 | 说明 |
|------|------|
| 左键拖拽 | 旋转视角 |
| 右键/中键拖拽 | 平移视角 |
| 鼠标滚轮 | 缩放 |
| 文件 → 打开 | 加载 3D 模型 |

### 支持的模型格式

通过 Assimp 库支持多种常见格式：
- `.obj`
- `.fbx`
- `.gltf` / `.glb`
- `.3ds`
- `.stl`
- 等等

## 许可证

本项目采用 MIT 许可证，详见 LICENSE 文件。