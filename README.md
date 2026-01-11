
# 编译与运行

仅包含最小的编译与运行步骤：

1) 安装系统构建依赖（Linux 示例）：

```bash
sudo apt-get install -y build-essential python3
```

2) 安装项目依赖：

```bash
npm install
```

3) 构建本地模块：

```bash
npm run build
```

4) 运行示例：

```bash
node index.js
```

如果构建失败或未生成 `build/Release/calc.node`，可尝试：

```bash
node-gyp configure build
```

