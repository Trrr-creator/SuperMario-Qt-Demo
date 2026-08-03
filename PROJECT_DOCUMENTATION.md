# SuperMario Qt Edition - 项目总控文档

## 1. 项目概述

### 1.1 项目名称
SuperMario Qt Edition

### 1.2 项目简介
基于 Qt 框架开发的 2D 超级马里奥风格平台跳跃游戏，采用经典瓦片地图系统，支持角色移动、跳跃、碰撞检测等核心游戏机制。

### 1.3 技术栈
- **框架**: Qt 5.x (Core + GUI + Widgets)
- **语言**: C++14
- **构建系统**: qmake
- **渲染**: QPainter 2D 绘图

---

## 2. 项目结构

```
C:\QtPrj\VbCd1\
├── SuperMario.pro      # 项目配置文件
├── main.cpp            # 程序入口
├── GameWindow.h/cpp    # 游戏窗口（渲染 + 输入）
├── GameEngine.h/cpp    # 游戏引擎（逻辑 + 碰撞）
├── Player.h/cpp        # 玩家角色
└── TileMap.h/cpp       # 瓦片地图系统
```

---

## 3. 模块架构

### 3.1 类关系图

```
┌─────────────────────────────────────────────────────────────┐
│                         main.cpp                            │
│  QApplication → GameWindow → GameEngine → Player + TileMap  │
└─────────────────────────────────────────────────────────────┘

┌──────────────┐       ┌──────────────┐
│  GameWindow  │──────→│  GameEngine  │
│  (View)      │       │  (Controller)│
└──────────────┘       └──────┬───────┘
       │                      │
       │                      ├──→ Player
       │                      └──→ TileMap
       │
       └── paintEvent() 渲染 Player + TileMap
```

### 3.2 数据流

```
输入事件 → GameWindow → GameEngine.handleKeyPress/Release
                              ↓
                         GameEngine.tick() [60FPS]
                              ↓
                    ┌─────────┴─────────┐
                    ↓                   ↓
              Player.update()    碰撞检测
                    ↓                   ↓
              物理计算            位置修正
                    ↓                   ↓
                    └─────────┬─────────┘
                              ↓
                      GameWindow.paintEvent()
                              ↓
                         渲染画面
```

---

## 4. 模块详细说明

### 4.1 main.cpp - 程序入口

| 功能 | 说明 |
|------|------|
| 创建 QApplication | Qt 应用初始化 |
| 创建 GameWindow | 游戏窗口实例 |
| 创建 GameEngine | 游戏引擎实例，绑定窗口 |
| 启动事件循环 | `app.exec()` |

### 4.2 GameWindow - 游戏窗口

**职责**: 渲染画面、接收输入

| 成员/方法 | 类型 | 说明 |
|-----------|------|------|
| `m_engine` | GameEngine* | 游戏引擎指针 |
| `WINDOW_WIDTH` | 800 | 窗口宽度 |
| `WINDOW_HEIGHT` | 600 | 窗口高度 |
| `BG_COLOR` | #5C94FC | 背景色（天空蓝）|
| `paintEvent()` | 重写 | 渲染地图和玩家 |
| `keyPressEvent()` | 重写 | 按键按下处理 |
| `keyReleaseEvent()` | 重写 | 按键释放处理 |

**渲染顺序**:
1. 填充背景色
2. 绘制 TileMap（背景层）
3. 绘制 Player（角色层）

### 4.3 GameEngine - 游戏引擎

**职责**: 游戏循环、输入处理、物理更新、碰撞检测

| 成员/方法 | 类型 | 说明 |
|-----------|------|------|
| `m_window` | GameWindow* | 窗口指针 |
| `m_timer` | QTimer* | 16ms 定时器（~60FPS）|
| `m_player` | Player | 玩家实例 |
| `m_tileMap` | TileMap | 地图实例 |
| `m_keys` | QSet<int> | 当前按下的键集合 |
| `tick()` | 虚函数 | 每帧更新逻辑 |
| `checkHorizontalCollision()` | 私有 | 水平碰撞检测 |
| `checkVerticalCollision()` | 私有 | 垂直碰撞检测 |
| `checkFallDeath()` | 私有 | 掉坑死亡检测 |

**tick() 执行顺序**:
```
1. 设置玩家移动状态（左右方向键）
2. 处理跳跃（空格/上方向键）
3. Player.update() - 物理更新
4. checkHorizontalCollision() - 水平碰撞修正
5. checkVerticalCollision() - 垂直碰撞修正
6. checkFallDeath() - 掉坑检测
```

### 4.4 Player - 玩家角色

**职责**: 角色状态管理、物理计算、动画渲染

**核心属性**:

| 属性 | 默认值 | 说明 |
|------|--------|------|
| `m_x, m_y` | (100, 468) | 位置坐标 |
| `WIDTH, HEIGHT` | 32×32 | 碰撞盒尺寸 |
| `SPEED` | 4 | 水平移动速度 |
| `GRAVITY` | 0.8 | 重力加速度 |
| `JUMP_FORCE` | -14.0 | 跳跃初速度 |
| `m_isOnGround` | true | 是否在地面 |
| `m_velocityY` | 0 | 垂直速度 |

**动画状态**:

| 状态 | 绘制尺寸 | 说明 |
|------|----------|------|
| 普通 | 32×32 | 正常站立 |
| 跳跃 | 28×36 | 空中拉伸 |
| 挤压 | 36×28 | 落地挤压（12帧）|

**颜色配置**:
- 身体: `#E40000`（红色）
- 脸部: `#FBC596`（肤色）

### 4.5 TileMap - 瓦片地图

**职责**: 地图数据管理、瓦片渲染、碰撞查询

**地图规格**:

| 参数 | 值 | 说明 |
|------|-----|------|
| `m_tileSize` | 32 | 瓦片像素尺寸 |
| `m_mapWidth` | 100 | 地图列数 |
| `m_mapHeight` | 19 | 地图行数 |
| 像素尺寸 | 3200×608 | 实际地图大小 |

**瓦片类型枚举**:

| ID | 名称 | 颜色 | 说明 |
|----|------|------|------|
| 0 | TILE_AIR | - | 空气（不绘制）|
| 1 | TILE_GROUND | #C84C0C | 地面砖块（棕色，带砖缝）|
| 2 | TILE_QUESTION | #F8B800 | 问号砖块（黄色，显示"?"）|
| 3 | TILE_HARD | #8B4513 | 硬砖块（深棕色）|
| 4 | PIPE_TOP_LEFT | #00A800 | 管道左上 |
| 5 | PIPE_TOP_RIGHT | #00A800 | 管道右上 |
| 6 | PIPE_BOTTOM_LEFT | #008800 | 管道左下 |
| 7 | PIPE_BOTTOM_RIGHT | #008800 | 管道右下 |

**核心方法**:

| 方法 | 说明 |
|------|------|
| `draw(QPainter*, int cameraX)` | 绘制可见范围内的瓦片 |
| `getTile(int col, int row)` | 获取指定位置瓦片类型 |
| `setTile(int col, int row, int type)` | 设置瓦片类型 |
| `isSolid(int col, int row)` | 判断是否为实体瓦片（type != 0）|
| `getTileRect(int col, int row)` | 获取瓦片矩形区域 |

---

## 5. 碰撞检测系统

### 5.1 水平碰撞

```cpp
// 检测玩家左右两侧是否与实体瓦片重叠
if (向右移动 && 右侧瓦片实体) {
    玩家X = 瓦片左边界 - 玩家宽度;
}
if (向左移动 && 左侧瓦片实体) {
    玩家X = 瓦片右边界;
}
```

### 5.2 垂直碰撞

```cpp
// 下落/站立检测（使用 feetY = py + ph，避免 QRect::bottom() 的 -1 问题）
if (velocityY >= 0) {
    footRow = feetY / tileSize;
    if (实体瓦片 && feetY >= tileTop) {
        玩家Y = tileTop - 高度;
        velocityY = 0;
        onGround = true;
    }
}

// 跳跃碰撞
if (velocityY < 0) {
    if (头部碰撞实体瓦片) {
        玩家Y = 瓦片底部;
        velocityY = 0;
        if (问号砖块) → 变为硬砖块;
    }
}
```

### 5.3 掉坑检测

```cpp
if (玩家Y > 地图高度 * 瓦片尺寸) {
    重置到起点;
}
```

---

## 6. 测试关卡设计

### 6.1 关卡布局

```
行 0-12:  空中平台（问号砖块、硬砖块）
行 13:    浮空平台
行 14-16: 管道区域
行 15-16: 地面平台
行 17-18: 地面（有坑）
```

### 6.2 坑的位置

| 坑编号 | 列范围 | 宽度 |
|--------|--------|------|
| 坑1 | 15-17 | 3格 |
| 坑2 | 35-37 | 3格 |
| 坑3 | 55-58 | 4格 |
| 坑4 | 75-77 | 3格 |

### 6.3 管道位置

| 管道 | 列位置 | 高度 |
|------|--------|------|
| 管道1 | 28-29 | 3格 |
| 管道2 | 52-53 | 2格 |
| 管道3 | 90-91 | 3格 |

---

## 7. 操控说明

| 按键 | 功能 |
|------|------|
| ← → | 左右移动 |
| ↑ / 空格 | 跳跃 |

---

## 8. 已知限制与待实现功能

### 8.1 当前限制
- 摄像机固定（cameraX = 0），无法滚动
- 无敌人系统
- 无计分系统
- 无音效
- 问号砖块只打印 qDebug，无金币效果

### 8.2 待实现功能
- [ ] 摄像机滚动系统
- [ ] 敌人（Goomba、Koopa）
- [ ] 金币系统
- [ ] 生命系统
- [ ] 关卡完成检测
- [ ] 音效与背景音乐
- [ ] 多关卡支持
- [ ] 存档系统

---

## 9. 构建与运行

### 9.1 使用 Qt Creator
1. 打开 `SuperMario.pro`
2. 配置构建套件（Kit）
3. 点击运行

### 9.2 命令行构建
```bash
qmake SuperMario.pro
make
./SuperMario
```

---

## 10. 版本历史

| 版本 | 日期 | 更新内容 |
|------|------|----------|
| 1.0 | - | 基础框架、玩家移动、跳跃 |
| 1.1 | - | 瓦片地图系统 |
| 1.2 | - | 碰撞检测系统 |

---

## 11. 核心常量速查表

| 常量 | 值 | 所在类 |
|------|-----|--------|
| WINDOW_WIDTH | 800 | GameWindow |
| WINDOW_HEIGHT | 600 | GameWindow |
| TILE_SIZE | 32 | TileMap |
| MAP_WIDTH | 100 | TileMap |
| MAP_HEIGHT | 19 | TileMap |
| PLAYER_WIDTH | 32 | Player |
| PLAYER_HEIGHT | 32 | Player |
| PLAYER_SPEED | 4 | Player |
| GRAVITY | 0.8 | Player |
| JUMP_FORCE | -14.0 | Player |
| GROUND_ROW | 17 | TileMap |
| START_X | 100 | Player |
| START_Y | 468 | Player |