# Mini Tools

一个小巧的 Windows 工具箱程序（仅 986 KB）

## 使用方法

运行 `BeautifulApp.exe`，点击按钮 4-8 打开对应的网址。

## 配置按钮

编辑 `config.txt` 自定义按钮：

```
4|TV|https://tv.cctv.com/live/cctv13/
5|D盘|http://192.168.6.79
6|练习|https://150700.xyz
7|智学|https://www.zhixue.com
8|工具|https://www.google.com
```

格式：`按钮ID|显示文字|URL`

修改后重启程序生效。

## 编译

```bash
.\build.bat
```

需要 GCC 编译器（推荐 TDM-GCC 或 MinGW）。

