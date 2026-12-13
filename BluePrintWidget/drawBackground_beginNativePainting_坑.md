# QGraphicsScene::drawBackground 中 beginNativePainting 导致所有 Item 不显示

## 环境

- Qt 6.9.3 (msvc2022_64)
- Windows + Visual Studio 18

## 现象

`QGraphicsScene` 子类重写了 `drawBackground` 绘制网格背景，Scene 中 `addItem` 添加的所有 `QGraphicsItem`（包括 Qt 自带的 `QGraphicsRectItem` 和自定义的 `BlueprintNode`）**全部不显示**，只有背景色和空白区域。

## 错误日志

运行时 QPainter 持续输出以下警告：

```
QPainter::end: Painter ended with 1 saved states
QPainter::setPen: Painter not active
QPainter::beginNativePainting: Painter not active
QPainter::end: Painter not active, aborted
QPainter::setPen: Painter not active
QPainter::restore: Unbalanced save/restore
QPainter::setWorldTransform: Painter not active
...（后续所有 Item 的 paint 全部报 "Painter not active"）
```

## 根因

`drawBackground` 中使用了 `painter->beginNativePainting()` / `painter->end()`，但**在 begin/end 之间调用了 QPainter 高层 API**（`drawLine`、`setPen`、`fillRect` 等）。

### 错误代码

```cpp
void BlueprintScene::drawBackground(QPainter* painter, const QRectF& rect)
{
    painter->fillRect(rect, _backgroundColor);   // ← 在 native painting 之前调用，OK

    QPen minorPen(_gridColor);
    minorPen.setWidthF(1.0);
    minorPen.setCosmetic(true);
    painter->setPen(minorPen);

    painter->beginNativePainting();               // ← 进入原生模式
    // ❌ 下面这些 QPainter API 在 native painting 模式下是非法/UB
    for (qreal x = firstX; x <= right; x += _gridSize)
        painter->drawLine(QPointF(x, top), QPointF(x, bottom));
    for (qreal y = firstY; y <= bottom; y += _gridSize)
        painter->drawLine(QPointF(left, y), QPointF(right, y));
    painter->end();                               // ← 此时 painter 状态已经崩了

    // ❌ 第二次 begin，painter 已经不 active
    painter->setPen(majorPen);
    painter->beginNativePainting();
    // ...
    painter->end();
}
```

### 为什么会崩

`beginNativePainting` 的设计意图是：**让 QPainter 暂时退到一边，你直接调用平台原生 GDI**（Windows 上是 `MoveToEx` / `LineTo` 等）。它是一个"**非对称进入**"操作：

1. 进入后 QPainter 内部状态机切换到 native 模式，高层 API（`drawLine`/`setPen`/`save`/`restore`）不再维护 painter 的内部状态
2. 混用 QPainter 高层 API 会导致 **save/restore 计数失衡**、**active 标志被意外清除**、**世界变换矩阵损坏**
3. `end()` 之后 painter 可能处于 "not active" 状态，**整个 Scene 的后续 item 绘制全部无效**

Qt 6 对此比 Qt 5 更严格，混用直接崩。

### 什么时候才用 beginNativePainting

只有在你明确要写**平台原生绘图代码**时才用，例如 Windows GDI：

```cpp
painter->beginNativePainting();
HDC hdc = painter->handle();   // 拿到原生 GDI 句柄
MoveToEx(hdc, 0, 0, nullptr);
LineTo(hdc, 100, 100);
painter->end();
// ← end 之后 QPainter 才能继续正常使用
```

**否则永远不要碰它。**

## 修复

**删除所有 `beginNativePainting` / `end` 调用**，直接用 QPainter 高层 API 画网格：

```cpp
void BlueprintScene::drawBackground(QPainter* painter, const QRectF& rect)
{
    painter->fillRect(rect, _backgroundColor);

    const qreal left   = rect.left();
    const qreal right  = rect.right();
    const qreal top    = rect.top();
    const qreal bottom = rect.bottom();

    const qreal firstX = qFloor(left  / _gridSize) * _gridSize;
    const qreal firstY = qFloor(top   / _gridSize) * _gridSize;

    // ====== 次要网格 ======
    QPen minorPen(_gridColor);
    minorPen.setWidthF(1.0);
    minorPen.setCosmetic(true);
    painter->setPen(minorPen);
    for (qreal x = firstX; x <= right; x += _gridSize)
        painter->drawLine(QPointF(x, top), QPointF(x, bottom));
    for (qreal y = firstY; y <= bottom; y += _gridSize)
        painter->drawLine(QPointF(left, y), QPointF(right, y));

    // ====== 主要网格（每 5 格一条） ======
    const int majorEvery = 5;
    const qreal majorSize = _gridSize * majorEvery;
    QPen majorPen(QColor(90, 90, 90, 160));
    majorPen.setWidthF(1.5);
    majorPen.setCosmetic(true);
    painter->setPen(majorPen);
    const qreal firstMajorX = qFloor(left / majorSize) * majorSize;
    const qreal firstMajorY = qFloor(top  / majorSize) * majorSize;
    for (qreal x = firstMajorX; x <= right; x += majorSize)
        painter->drawLine(QPointF(x, top), QPointF(x, bottom));
    for (qreal y = firstMajorY; y <= bottom; y += majorSize)
        painter->drawLine(QPointF(left, y), QPointF(right, y));

    // ====== 坐标轴原点 ======
    QPen originPen(QColor(120, 120, 120, 200));
    originPen.setWidthF(2.0);
    originPen.setCosmetic(true);
    painter->setPen(originPen);
    painter->drawLine(QPointF(0, top),  QPointF(0, bottom));   // Y 轴
    painter->drawLine(QPointF(left, 0), QPointF(right, 0));    // X 轴
}
```

修复后运行，错误日志全部消失，4 个测试节点（Event/Function/Branch/Variable）+ 红色诊断方块同时正常显示。

## 快速定位方法

遇到"item 不显示"且 painter 报 "not active" 时，按这个顺序排查：

1. **搜代码里有没有 `beginNativePainting`** — 90% 的情况是它
2. 检查每个 `beginNativePainting` 后面是不是**紧跟 GDI/原生 API**，还是混了 QPainter 高层调用
3. 确认 `begin` / `end` 是否**严格配对**（不能只开不关、不能嵌套）
4. 如果不是 native painting 的问题，查 `drawBackground` / `drawForeground` 里有没有 `painter->save()` 多于 `restore()`

## 同类坑索引

| 坑 | 症状 | 修复 |
|---|---|---|
| `beginNativePainting` 混 QPainter API | 所有 item 不显示 + "Painter not active" | 删掉，纯用 QPainter |
| `save()` 多于 `restore()` | 结束时 "Painter ended with N saved states" | 配对 |
| 在 `drawBackground` 里创建临时 QPainter | 可能和 scene painter 状态冲突 | 不要嵌套 |
| `setClipRect` 忘了 `resetClip` | 后续 item 被异常裁剪 | 配对或用 save/restore 包裹 |
