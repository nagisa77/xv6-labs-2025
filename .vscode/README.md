# xv6 VS Code配置

首次打开或切换实验分支/修改Makefile后，运行任务“xv6: 刷新 clangd 编译配置”，或：

```sh
python3 .vscode/refresh_compile_commands.py
```

clangd读取当前Makefile的头文件路径与实验宏，kernel/user按RISC-V freestanding代码分析；宿主mkfs仍按本机目标。新增练习C文件即使尚未加入UPROGS也能获取同类编译参数，实际构建仍需按实验说明添加UPROGS。

.clangd还为单独打开的xv6头文件补齐其依赖的类型/结构声明上下文。这只影响编辑器解析，不改课程源码或make编译过程。不需要加入宿主stdlib.h、stdio.h或string.h；xv6自己的函数声明在user/user.h。

警告保留显示，clangd不把Clang独有警告提升为错误；真实Makefile保持原状。若旧诊断仍在，命令面板运行“clangd: Restart language server”。

compile_commands.json含本机路径，自动生成并本地忽略；.clangd与.vscode配置应保留，删除/回滚后需要重新生成。
