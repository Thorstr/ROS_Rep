# Chapter 2–3 · ROS 2 C++ 基础、节点与话题通信

本仓库包含 ROS 2 学习过程第二、三章的代码实践，环境为 **Ubuntu 22.04 + ROS 2 Humble**。
内容围绕四条线展开：

1. **C++ 现代特性**：智能指针（`std::shared_ptr`）、Lambda 表达式、`std::function` / `std::bind`、`std::thread` 多线程；
2. **ROS 2 节点编写**：从最简单的 `main` 函数节点，到面向对象方式继承 `rclcpp::Node` 的自定义节点；
3. **第三方库实战**：用 header-only 的 [cpp-httplib](https://github.com/yhirose/cpp-httplib) 写一个并发下载小工具，把回调、线程、HTTP 客户端串起来；
4. **ROS 2 话题通信**：在 `turtlesim` 中练习定时发布速度指令，以及订阅位姿并根据反馈控制海龟。

`chapter2_ws` 下的 `demo_cpp_pkg` 包含第二章示例，`chapter3_ws` 下的 `demo_cpp_topic` 包含第三章示例。两个工作空间分别用 `colcon` 构建，并通过 `ros2 run` 运行。

---

## 一、目录结构

```
chapter2/
├── README.md                     # 本文件
├── .gitignore                    # 忽略 build/install/log 等构建产物
├── .vscode/
│   ├── c_cpp_properties.json     # VS Code C/C++ 头文件路径配置（含 /opt/ros/$ROS_DISTRO/include）
│   └── settings.json             # CMake 源目录配置
├── chapter2_ws/                  # C++ 与 ROS 2 节点基础
│   └── src/
│       └── demo_cpp_pkg/
│           ├── CMakeLists.txt
│           ├── package.xml
│           ├── LICENSE
│           ├── include/
│           │   └── cpp-httplib/        # 随包引入的第三方 HTTP 库
│           └── src/
│               ├── cpp_node.cpp            # 最小可运行节点
│               ├── person_node.cpp         # 继承 rclcpp::Node 的自定义节点
│               ├── learn_shared_ptr.cpp    # 智能指针示例
│               ├── learn_lambda.cpp        # Lambda 表达式示例
│               ├── learn_function.cpp      # std::function / std::bind 示例
│               └── learn_thread.cpp        # 多线程 + HTTP 并发下载示例
└── chapter3_ws/                  # ROS 2 话题通信
    └── src/
        └── demo_cpp_topic/
            ├── CMakeLists.txt
            ├── package.xml
            ├── LICENSE
            └── src/
                ├── turtle_circle.cpp      # 定时发布速度指令
                └── turtle_control.cpp     # 订阅位姿并反馈控制
```

---

## 二、环境要求

| 项目 | 版本 / 说明 |
| --- | --- |
| 操作系统 | Ubuntu 22.04（WSL 2 亦可） |
| ROS 2 | Humble Hawksbill |
| 构建工具 | `colcon`、`ament_cmake` |
| 编译器 | GCC，C++17 |
| 第三方库 | cpp-httplib 0.12.2（已放在 `include/cpp-httplib/`，无需额外安装） |
| 编辑器 | VS Code + C/C++、CMake Tools 插件（可选） |

`demo_cpp_pkg` 的 ROS 2 依赖为 `rclcpp`；`demo_cpp_topic` 还需要 `geometry_msgs` 和 `turtlesim`。如果环境中没有 `turtlesim`，可在 Ubuntu 中执行 `sudo apt install ros-humble-turtlesim`。运行仿真时需要可用的图形环境（例如 WSLg）。
`std::thread` 在 Ubuntu 22.04（glibc ≥ 2.34）上无需额外链接 `-pthread`，`pthread` 已合并进 libc。

---

## 三、构建第二章示例（`demo_cpp_pkg`）

```bash
# 1. 加载 ROS 2 环境
source /opt/ros/humble/setup.bash

# 2. 进入工作空间
cd chapter2_ws

# 3. 构建（--symlink-install 让 Python/资源文件修改后无需重新编译）
colcon build --symlink-install

# 4. 加载当前工作空间的环境（每开新终端都要执行一次）
source install/setup.bash
```

只编译单个包时：

```bash
colcon build --packages-select demo_cpp_pkg
```

---

## 四、可执行程序一览

| 程序名 | 源文件 | 是否依赖 ROS 2 | 说明 |
| --- | --- | --- | --- |
| `cpp_node` | `src/cpp_node.cpp` | 是 | 最小 ROS 2 节点，打印一句问候 |
| `person_node` | `src/person_node.cpp` | 是 | 继承 `rclcpp::Node` 的自定义节点，带成员变量与方法 |
| `learn_shared_ptr_node` | `src/learn_shared_ptr.cpp` | 否 | 演示 `shared_ptr` 的引用计数与地址 |
| `learn_lambda_node` | `src/learn_lambda.cpp` | 否 | 演示 Lambda 表达式与按值捕获 |
| `learn_function_node` | `src/learn_function.cpp` | 否 | 演示用 `std::function` 统一封装三类可调用对象 |
| `learn_thread_node` | `src/learn_thread.cpp` | 否 | 三个线程并发下载 `novel1~3.txt`，完成后回调打印 |

### 运行方式

```bash
# ROS 2 节点
ros2 run demo_cpp_pkg cpp_node
ros2 run demo_cpp_pkg person_node

# 纯 C++ 示例，打印完自动退出
ros2 run demo_cpp_pkg learn_shared_ptr_node
ros2 run demo_cpp_pkg learn_lambda_node
ros2 run demo_cpp_pkg learn_function_node

# 并发下载示例（需要先起一个本地 HTTP 服务，见第五章）
ros2 run demo_cpp_pkg learn_thread_node
```

> `cpp_node`、`person_node` 内部调用了 `rclcpp::spin()`，会阻塞等待，需 `Ctrl+C` 结束；
> 其余 `learn_*` 都是普通的 `main` 程序，执行完自行退出。

### 预期输出

```
# cpp_node
[INFO] [xxxxx] [cpp_node]:  你好 C++ 节点！

# person_node
[INFO] [xxxxx] [cpp_node]: 我是法外狂徒张三, 今年18岁, 我现在正在吃鱼香ROS
```

`learn_thread_node` 的输出见第五章。

---

## 五、并发下载示例（`learn_thread.cpp`）

### 1. 先准备一个本地 HTTP 服务

程序会去 `http://127.0.0.1:8000` 拉取三个文件，所以需要先在某个目录里放好文件并起一个静态文件服务：

```bash
# 准备测试文件（内容随意，中英文都可以）
mkdir -p ~/novels && cd ~/novels
echo "第一章 这是一段测试文本..." > novel1.txt
echo "第二章 这也是一段测试文本..." > novel2.txt
echo "第三章 这还是一段测试文本..." > novel3.txt

# 起一个静态文件服务，默认监听 IPv4 的 0.0.0.0:8000，当前目录即为网站根目录
python3 -m http.server 8000

# 另开终端验证服务是否正常，期望返回 HTTP/1.0 200 OK
curl -I http://127.0.0.1:8000/novel1.txt
```

### 2. 再运行节点

```bash
ros2 run demo_cpp_pkg learn_thread_node
```

预期输出（线程 ID 与下载顺序不固定，三行"开始"和"完成"会交错出现）：

```
[线程 140234567890112] 开始下载 /novel1.txt
[线程 140234559497408] 开始下载 /novel2.txt
[线程 140234551104704] 开始下载 /novel3.txt
下载完成：/novel1.txt 共：18 字，内容为：第一章 这是一段测试文本...
下载完成：/novel2.txt 共：18 字，内容为：第二章 这也是一段测试文本...
下载完成：/novel3.txt 共：18 字，内容为：第三章 这还是一段测试文本...
```

### 3. 代码要点

**① 回调参数用 `std::function` 抽象**

```cpp
using DownloadCallback = std::function<void(const std::string &path, const std::string &result)>;
```

调用方传入 Lambda 即可，`Download` 类完全不关心回调具体长什么样，这就是 `learn_function.cpp` 里那套机制的实战用法。

**② 并发：每个请求一个线程**

```cpp
threads_.emplace_back([this, host, path, callback]() { download(host, path, callback); });
```

`std::thread` 的构造参数是"可调用对象 + 它的参数"，用 Lambda 捕获比 `std::bind` 直观。

**③ 必须处理失败分支**

```cpp
auto response = client.Get(path);
if (!response) { /* 连接失败、超时、DNS 解析失败 */ }
if (response->status != 200) { /* 404、500 等 HTTP 错误 */ }
```

只写 `if (response && response->status == 200) { callback(...); }` 而没有 `else`，出错时程序**一个字都不打印**，
表现出"代码没执行"的假象——这是这个示例最容易踩的坑。失败时打印 `httplib::to_string(response.error())`
和 `response->status`，才能快速定位是服务没起、路径不对还是超时。

**④ 不要 `detach()`，要 `join()`**

```cpp
~Download()
{
    for (auto &t : threads_) if (t.joinable()) t.join();
}
```

原写法 `download_thread.detach()` 有两个隐患：

- `main` 一 `return`，进程退出，**尚未跑完的下载线程被直接杀死**；
- `Download download` 是栈对象，`main` 结束时析构，而 detached 线程仍在访问 `this`，**悬空指针（UB）**，可能段错误。

改成把线程存进 `std::vector<std::thread>`、在析构函数里 `join()`，就既保证了"下载全部完成才退出"，
也不需要再靠 `sleep_for(10s)` 硬等。

**⑤ 设超时**

```cpp
client.set_connection_timeout(5, 0);   // 连接超时 5 秒
client.set_read_timeout(30, 0);        // 读取超时 30 秒
```

不设超时的话，连不上时 `Get()` 可能长时间阻塞，看起来就像"卡死没反应"。

---

## 六、其他源码要点

### 1. `learn_shared_ptr.cpp` —— 智能指针

- `std::make_shared<T>(...)` 创建对象，返回 `shared_ptr`；
- `use_count()` 查看引用计数，`get()` 查看裸指针地址；
- `p2 = p1` 使引用计数变为 2；`p1.reset()` 后降为 1，对象仍由 `p2` 持有，不会提前释放。

### 2. `learn_lambda.cpp` —— Lambda 表达式

```cpp
auto add = [](int a, int b) -> int { return a + b; };   // 无捕获
auto print_sum = [sum]() -> void { ... };               // 按值捕获外部变量
```

`[]` 捕获列表、`()` 参数列表、`->` 返回类型、`{}` 函数体。

### 3. `learn_function.cpp` —— `std::function` 与 `std::bind`

- 自由函数、Lambda、成员函数都能装进同一个 `std::function<void(const std::string&)>`；
- 成员函数需要 `std::bind(&Class::method, &obj, std::placeholders::_1)` 绑定对象与占位参数；
- 这样调用方可以完全忽略可调用对象的真实类型，实现统一的回调接口。

### 4. `cpp_node.cpp` —— 最小节点

固定四步：`rclcpp::init()` → `make_shared<rclcpp::Node>()` → `rclcpp::spin()` → `rclcpp::shutdown()`。

### 5. `person_node.cpp` —— 面向对象的节点

```cpp
class PersonNode : public rclcpp::Node
{
public:
    PersonNode(const std::string &node_name, const std::string &name, const int &age)
    : Node(node_name) { ... }
    void eat(const std::string &food_name) { ... }
};
```

通过继承 `rclcpp::Node`，把节点参数（姓名、年龄）和业务方法封装进类中，
用构造函数初始化列表把 `node_name` 透传给基类，是后续编写复杂节点的标准写法。

---

## 七、常见问题

### 构建与运行

- **`ros2: command not found`**：忘记 `source /opt/ros/humble/setup.bash`。
- **`Package 'demo_cpp_pkg' not found`**：忘记 `source install/setup.bash`，或构建失败；可查看 `log/latest_build` 下的日志。
- **修改代码后运行结果没变**：未重新 `colcon build` 或未重新 `source install/setup.bash`。可以用 `ls -l install/demo_cpp_pkg/lib/demo_cpp_pkg/` 对比二进制与源码的修改时间。
- **VS Code 报找不到 `rclcpp/rclcpp.hpp`**：确认在已加载 ROS 环境的终端中启动 VS Code，`c_cpp_properties.json` 已把 `/opt/ros/${ROS_DISTRO}/include` 加入头文件路径。
- **Windows 侧访问 WSL 路径编译报错**：建议直接在 WSL 终端里构建，避免 `\\wsl.localhost\...` 网络路径带来的权限与 I/O 问题。

### `learn_thread_node` 没有下载 / 没有输出

按下面的顺序排查，程序现在的日志会直接告诉你卡在哪一步：

| 现象 | 原因 | 处理 |
| --- | --- | --- |
| 只有"开始下载"，没有"完成"，也没有"失败" | 跑的是旧二进制（旧版没有失败分支） | 重新 `colcon build` 并 `source install/setup.bash` |
| `[失败] ... 请求失败：Connection` | 8000 端口没有服务，或端口被占用 | 确认 `python3 -m http.server 8000` 在跑；`ss -ltnp \| grep 8000` 查占用 |
| `[失败] ... HTTP 状态码 404` | 文件不在服务根目录、文件名大小写不一致、路径带多余空格（如 `" /novel1.txt"`） | 在起服务的目录 `ls` 确认三个文件存在 |
| `[失败] ... 请求失败：Timeout` | 服务在跑但响应太慢，或防火墙拦截 | 调大 `set_read_timeout`，或先在浏览器/`curl` 里确认能打开 |
| `Connection` 但 `curl 127.0.0.1` 正常 | `localhost` 解析到 `::1`（IPv6），而 `python -m http.server` 只监听 IPv4 | 把 host 写成 `http://127.0.0.1:8000` |
| 程序输出几行后异常退出（`Segmentation fault`） | 旧代码 `detach()` 后 `Download` 对象已析构，线程访问悬空 `this` | 用当前版本（析构函数里 `join()`） |

---

## 八、第三章：海龟话题通信（`demo_cpp_topic`）

| 程序 | 订阅 | 发布 | 行为 |
| --- | --- | --- | --- |
| `turtle_circle` | 无 | `/turtle1/cmd_vel`（`geometry_msgs/msg/Twist`） | 每秒发布一次速度指令：`linear.x = 1.0`、`angular.z = 0.5`，让海龟画圆。 |
| `turtle_control` | `/turtle1/pose`（`turtlesim/msg/Pose`） | `/turtle1/cmd_vel`（`geometry_msgs/msg/Twist`） | 根据当前位置和朝向控制海龟驶向 `(1.0, 1.0)`：角度误差大于 `0.2 rad` 时原地转向，否则按距离比例前进，线速度上限为 `3.0`；距离不超过 `0.1` 时发送零速度。 |

### 构建与运行

在仓库根目录打开终端，启动仿真：

```bash
source /opt/ros/humble/setup.bash
ros2 run turtlesim turtlesim_node
```

再从仓库根目录打开第二个终端，构建并运行其中一个控制程序：

```bash
source /opt/ros/humble/setup.bash
cd chapter3_ws
colcon build --symlink-install --packages-select demo_cpp_topic
source install/setup.bash
ros2 run demo_cpp_topic turtle_circle
```

想改试目标点控制时，先用 `Ctrl+C` 停止 `turtle_circle`，再在第二个终端执行：

```bash
ros2 run demo_cpp_topic turtle_control
```

两个程序都向 `/turtle1/cmd_vel` 发布指令，不要同时运行。如果想让海龟从初始位置重新开始，可以重启 `turtlesim_node`。

### 观察话题

在另一个已加载 ROS 2 环境的终端运行以下任一命令；按 `Ctrl+C` 停止观察：

```bash
ros2 topic echo /turtle1/pose
ros2 topic echo /turtle1/cmd_vel
```

---

## 九、许可证

`demo_cpp_pkg` 和 `demo_cpp_topic` 均遵循 `Apache-2.0` 许可证，详见各包目录下的 `LICENSE`。
第三方库 `include/cpp-httplib/` 遵循其自带的 MIT 许可证，详见该目录下的 `LICENSE`。
