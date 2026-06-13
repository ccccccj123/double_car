# 第二十届智能车双车工程

本仓库用于保存第二十届智能车竞赛双车方案的前车和后车嵌入式工程。两个工程均基于逐飞 TC264/AURIX 开源库与 TASKING/ADS 开发环境组织，主要业务代码放在各自工程的 `code` 与 `user` 目录下。

## 工程目录

```text
20届双车/
├── front_7.16/
│   └── front_7.16/        前车工程
└── back_car/
    └── back_car/          后车工程
```

## 前车工程

路径：`front_7.16/front_7.16`

主要目录：

- `code/`：前车业务代码，包括图像处理、PID、编码器、IMU、控制输出、按键调参、VOFA 通信等。
- `user/`：CPU0/CPU1 入口、中断配置与中断服务函数。
- `libraries/`：逐飞与英飞凌底层库。
- `.project`、`.cproject`、`.settings/`：ADS/Eclipse 工程配置。
- `Lcf_Tasking_Tricore_Tc.lsl`：TASKING 链接脚本。

当前控制链路大致为：

1. CPU1 主循环执行图像处理，输出赛道偏差、圆环、停车、保护等状态。
2. 周期中断读取编码器和 IMU，并调用控制测试或正式控制入口。
3. 控制模块根据图像状态、编码器、IMU 和 PID 输出左右轮目标与 PWM。
4. CPU0 主循环处理按键、VOFA、无刷/风扇和安全相关逻辑。

## 后车工程

路径：`back_car/back_car`

主要目录：

- `code/`：后车业务代码，包括初始化、图像、编码器、驱动和控制逻辑。
- `user/`：CPU 入口、中断配置与中断服务函数。
- `libraries/`：逐飞与英飞凌底层库。
- `.project`、`.cproject`、`.settings/`、`.ads/`：ADS/Eclipse 工程配置。
- `Lcf_Tasking_Tricore_Tc.lsl`：TASKING 链接脚本。

## 开发环境

建议使用原工程匹配的 ADS/TASKING 环境打开工程：

1. 打开 ADS/Eclipse 工作区。
2. 通过 `Import Existing Projects into Workspace` 导入 `front_7.16/front_7.16` 和 `back_car/back_car`。
3. 确认 TASKING 工具链、逐飞库路径和工程 include path 正常。
4. 分别 Build 前车和后车工程。

## 上传 GitHub 注意事项

仓库根目录已提供 `.gitignore`，默认排除：

- ADS 工作区临时目录 `.metadata/`。
- 构建输出目录 `Debug/`、`Release/`。
- 压缩包、技术检查表等非工程文件。
- 本地辅助文档目录 `docs/superpowers/`。

上传时建议只添加以下内容：

```powershell
git add README.md .gitignore front_7.16 back_car
git status --short
```

确认没有压缩包、`.metadata`、`Debug` 构建产物或本地辅助文档后，再提交并推送到 GitHub。
