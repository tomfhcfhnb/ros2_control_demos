# D20260922 RobotSupervisor 编码器回放

在练习根目录执行 `bash 03_测试证据/run.sh`。需要 Bash、g++（C++17）和 sha256sum。脚本在临时目录编译，重放后逐字节比对归档 stdout。用 `bash 03_测试证据/run.sh record` 可重新生成证据。

每行输入三个空白分隔的整数，依次为设备采样时间（非负、严格递增的 ms）、左累计 tick、右累计 tick。首帧 base_ms=NA，dt 和两轮差值记 0。base_ms 是计算前的基准时间，next_base 是处理后的时间与两轮累计 tick。标志 1 表示真。dt 超过 100 ms 时保留位姿，舍弃本段运动，整帧替换基准。未积分时轮速记 NA。

轮半径按题设取 0.05 m，每圈 1000 tick，轮距沿用 DiffBot 的 0.10 m。每轮线速度为 Δtick × 2π × 0.05 / 1000 / Δt（秒）。两轮线速度均值乘 Δt 得中心弧长，右减左的速度差乘 Δt 再除轮距得转角。按恒速圆弧的弦长和中间航向更新 x、y（m），yaw（rad）逆时针为正。初始三项均为零。

## G0 上游对照

指定提交见 03_测试证据/G0.txt，末行命令后无输出代表工作区干净。example_2/hardware/diffbot_system.cpp 的 read() 按速度命令乘周期累加模拟关节位置，write() 将命令复制到对应状态。example_2/bringup/config/diffbot_controllers.yaml 配置轮半径 0.015 m，open_loop 为 true，控制器用命令速度估算里程。cmd_vel_timeout 为 0.5 s，针对速度命令超时。本练习独立读取编码器，用设备时间判断采样间隔，无需 ROS。
