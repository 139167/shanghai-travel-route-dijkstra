# 上海旅游景点的路线规划模型 · Dijkstra

用图论给"一天跑完几个上海景点，怎么走最省时间"建模：把景点抽象成顶点、景点间距离抽象成边权，求两点间最短路径。

这个仓库是课题的**代码部分**（论文与参考文献不随仓库分发）。

---

## 问题建模

- **顶点**：12 个景点，编号 0–11
- **边**：两个景点之间可达则连边，权重为路程/耗时
- **目标**：给定起点和终点，求最短路径与总距离

图的完整数据在 `scripts/plot_mst_and_path.py` 里（**52 条无向边**，见 `add_weighted_edges_from` 列表），`src/main.cpp` 里用的是一份精简子图。

示例（`main.cpp` 的精简子图，边权即距离）：

| 起点 | 终点 | 权重 |
|---:|---:|---:|
| 0 | 1 | 67 |
| 0 | 3 | 27 |
| 2 | 3 | 19 |
| 3 | 5 | 68 |
| 3 | 9 | 71 |
| 3 | 11 | 57 |
| 5 | 6 | 43 |
| 9 | 10 | 88 |

完整图的可视化见 `figures/Figure None.png`（原始图）和 `figures/Figure MinSpanTree.png`（最小生成树）。

---

## 两种做法

### 1. 基准：堆优化 Dijkstra

`src/main.cpp`，标准实现：

- `priority_queue` 小根堆，`O((V+E) log V)`
- 用 `prev[]` 记录前驱，回溯出完整路径
- 距离用 `INF` 初始化，过期堆元素靠 `if (d > dist[u]) continue;` 跳过

### 2. 优化：先建最小生成树，再在 MST 上跑 Dijkstra

`scripts/plot_mst_and_path.py`。思路是旅游场景里"绕远路"没有意义，可以先用 **Kruskal/Prim 求 MST** 把图削成一棵树，再在树上搜路径——边数从 E 降到 V−1，查询更快。

代价是可能丢掉非 MST 边上的更短路径（MST 保证的是"连通总代价最小"，不是"任意两点最短"）。所以这是**近似**，不是精确算法。

---

## 结果对比

| 对照 | 图 |
|---|---|
| 优化前 / 优化后（4-1） | ![4-1](figures/4-1%20Opt%20Figure.png) ![4-1 UnOpt](figures/4-1%20UnOpt%20Figure.png) |
| 带标注版本 | ![4-1 Label](figures/4-1%20With%20Lable%20Opt.png) |
| 实例（5-7） | ![5-7](figures/5-7%20Example%20Opt.png) |
| 最小生成树 | ![MST](figures/Figure%20MinSpanTree.png) |

`figures/` 下还有 `Figure None.png`（原始图）和 `Index.png`（带节点编号的索引图）。

---

## 运行

### C++ 求解器

```bash
# 方式一：CMake
cmake -B build
cmake --build build
./build/dijkstra

# 方式二：直接编译
g++ -O2 -std=c++17 src/main.cpp -o dijkstra
./dijkstra
```

输入起终点编号，输出最短距离和路径：

```
Vertices: 0..11
Source = 0
Target = 6

Shortest distance from 0 to 6: 138
Shortest path: 0 -> 3 -> 5 -> 6
```

### 随机图生成器

```bash
./build/graph_gen
# 输入顶点数和边数，输出一份随机邻接表，用于压测
```

### Python 可视化

```bash
pip install networkx matplotlib
python scripts/plot_graph.py          # 画原始图
python scripts/plot_mst.py            # 画最小生成树
python scripts/plot_mst_and_path.py   # 交互式：输入起终点，高亮最短路
```

### Web 展示页

直接双击 `web/index.html`，或起个静态服务器：

```bash
python -m http.server 8000 --directory web
```

---

## 目录

```
├── src/
│   ├── main.cpp            Dijkstra 求解器（堆优化 + 路径回溯）
│   └── graph_gen.cpp       随机图生成器
├── scripts/
│   ├── plot_graph.py       原始图可视化
│   ├── plot_mst.py         最小生成树可视化
│   └── plot_mst_and_path.py  交互式最短路查询
├── web/                    HTML 展示页
├── figures/                论文用的结果图
└── CMakeLists.txt
```

---

## 关于旧版

`src/main.cpp` 早期版本有个错误：调用 `get_shortest_path()` 时传的是**距离数组** `distances`，而函数需要的是**前驱数组** `prev`，导致路径永远打印不出来。已修正——现在 `dijkstra()` 通过引用参数同时返回 `dist` 和 `prev`。

`scripts/plot_mst_and_path.py` 的输入校验也写反了（`Target == Source` 应为 `Target != Source`），已修正。

---

## 许可证

MIT
