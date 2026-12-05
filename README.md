# 上海地铁路线规划

双击 `start-qt.cmd` 打开 Qt 桌面版。输入站名或编号，也可以在地图上点选起点和多个终点。规划后可比较距离最短与预计用时最短方案，查看预计票价，并按乘坐线路展开沿途站点。

## 启动、编译和路线数据

| 文件 | 用途 |
| --- | --- |
| `README.md` | 启动方式和项目文件说明。 |
| `start-qt.cmd` | 启动 Qt 桌面版。找不到 `MetroQt.exe` 时，先调用编译脚本。 |
| `build-qt.cmd` | 用 MSVC、CMake 和 Ninja 编译 Qt 程序，并部署 Windows 运行库和插件。 |
| `Stations.txt` | 记录每个站点的编号、所属线路数量和线路编号。 |
| `Station_names.txt` | 记录站点编号、中文站名和所属线路，用于搜索和查编号。 |
| `Edges.txt` | 记录双向区间的起点、终点、距离权值和线路编号。权值每单位为 100 米，由估算里程换算而来。线路 `90` 表示出站步行。共轨区间可按线路分别记录。 |
| `web/network-layout.json` | 提供绘图所需的站点坐标、线路颜色和区间折线。Qt 仍按这个路径读取地图数据。 |
| `route_planner.h` | Qt 使用的路线算法，定义站间边、规划结果以及距离、预计用时和换乘的计算。 |

## Qt 源代码

| 文件 | 用途 |
| --- | --- |
| `qt/CMakeLists.txt` | 配置 Qt Widgets 项目的编译目标、依赖和数据目录。 |
| `qt/main.cpp` | 创建 Qt 应用、加载线网数据并打开主窗口。 |
| `qt/mainwindow.ui` | Qt Designer 界面布局，包括选站区、线路图和规划结果。 |
| `qt/mainwindow.h` | 声明主窗口及选站、规划、展示结果所用的成员。 |
| `qt/mainwindow.cpp` | 实现选站和规划交互，显示路程、用时、票价及每段的站点展开按钮。 |
| `qt/network.h` | 定义站点、线路、区间和线网数据结构。 |
| `qt/network.cpp` | 读入三个 TXT 和地图 JSON，检查编号和区间是否一致。 |
| `qt/railmap.h` | 声明地图组件及其缩放、选站和路线高亮接口。 |
| `qt/railmap.cpp` | 实际绘制站点、线路、区间权值和规划路线，处理地图拖动及点选。 |
| `qt/fare.h` | 声明全程票价估算结果和计算接口。 |
| `qt/fare.cpp` | 应用普通地铁阶梯票价、换乘计费和磁浮、市域机场线、金山铁路的单人全价。 |

## 原命令行版和编辑器配置

| 文件 | 用途 |
| --- | --- |
| `main3.cpp` | 原命令行程序，读入起点和多个终点，在终端打印两种规划方案。它使用自己的规划算法。 |
| `build.cmd` | 将 `main3.cpp` 编译为 `build/rail-route-planner.exe`。 |
| `.vscode/settings.json` | 指定 VS Code 使用的 Qt CMake 源码目录。 |
| `.vscode/tasks.json` | 为 VS Code 配置命令行程序的编译任务。 |
| `.vscode/launch.json` | 在 VS Code 中编译并调试命令行程序。 |
| `.vscode/c_cpp_properties.json` | 配置 C++ 补全所用的 MSVC 编译器和 C++17 标准。 |

运行命令行版时，从项目根目录执行 `build\rail-route-planner.exe`，这样程序可以读取三个 TXT。终点以空格分隔，用 `-1` 结束，例如 `63 66 -1`。

## `build` 目录

| 文件或目录 | 用途 |
| --- | --- |
| `build/rail-route-planner.exe` | 已编译的命令行程序。 |
| `build/qt-widget/MetroQt.exe` | 已编译的 Qt 桌面程序。 |
| `build/qt-widget/MetroQt.previous-*.exe`（如有） | 更新时留下的旧版备份。旧窗口关闭后可移入回收站。 |
| `build/qt-widget/Qt6Core.dll` | Qt 的基础组件，包括事件循环、文件处理和数据类型。 |
| `build/qt-widget/Qt6Gui.dll` | 绘图、字体和图像等界面基础组件。 |
| `build/qt-widget/Qt6Widgets.dll` | 窗口、按钮、列表和地图视图等控件。 |
| `build/qt-widget/Qt6Network.dll` | Qt 网络组件，供部署的网络信息与 TLS 插件使用。 |
| `build/qt-widget/d3dcompiler_47.dll`、`dxcompiler.dll`、`dxil.dll` | Windows 图形渲染所用的着色器编译和处理组件。 |
| `build/qt-widget/platforms/qwindows.dll` | 将 Qt 接到 Windows 窗口系统。 |
| `build/qt-widget/styles/qmodernwindowsstyle.dll` | Windows 的 Qt 控件样式。 |
| `build/qt-widget/imageformats/qgif.dll`、`qico.dll`、`qjpeg.dll` | 分别提供 GIF、ICO 和 JPEG 格式支持。 |
| `build/qt-widget/generic/qtuiotouchplugin.dll` | Qt 的 TUIO 触控输入插件。 |
| `build/qt-widget/networkinformation/qnetworklistmanager.dll` | Qt 的 Windows 网络状态插件。 |
| `build/qt-widget/tls/qcertonlybackend.dll`、`qschannelbackend.dll` | 分别提供证书处理和 Windows Schannel 安全连接支持。 |
| `build/qt-sdk/6.8.3/msvc2022_64/` | 本机用于重新编译的 Qt SDK，包含头文件、库、工具、插件和文档。 |

重新编译会生成 CMake、Ninja 缓存以及 `.obj`、`.pdb` 等中间文件。只运行桌面版时，使用 `start-qt.cmd` 即可。
