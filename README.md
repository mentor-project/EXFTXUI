# EXFTXUI

[中文](#中文) | [English](#english)

---

## 中文

EXFTXUI 是对 FTXUI 组件模型的重设计与增强：将组件状态显式外化为独立的状态对象，使用无状态渲染函数，并补充了一批常用组件与交互改进。

### 设计理念

每个组件拆分为四层：

| 层 | 目录 | 职责 |
| --- | --- | --- |
| State | `include/exftxui/State/` | 显式状态对象（如 `OptionListState`、`ConfirmDialogState`），持有全部可变数据与纯状态转换方法。 |
| Element | `include/exftxui/Element/` | 原子控件的无状态元素构建函数（如 `renderStateLessOption`、`renderStateLessButton`、`wrappedtext`）。 |
| Event | `include/exftxui/Event/` | 纯事件状态转换：`handleXxxEvent(state, event) -> bool`，返回事件是否被消费。 |
| Component | `include/exftxui/Component/` | 组合状态对象与元素构建函数的无状态视图（如 `renderOptionList`、`renderConfirmDialog`）。 |
| Helper | `include/exftxui/Helper/` | 公共辅助：键盘判定（`isKeyLeft/Right/Up/Down`、`isKeyPress` 等）、鼠标判定（`isLeftMousePress`、`isLeftPressInside` 等）与盒子尺寸（`getBoxWidth/Height`）。 |

状态由调用方显式拥有，带来以下好处：

- 渲染是状态的纯函数，易于组合进任意 FTXUI 布局；
- 事件处理只修改传入的状态对象，无需终端即可单元测试；
- 不依赖 `ftxui::Component` 的回调与生命周期管理；
- 复合状态通过引用组合复用：`ConfirmDialogState` 和 `DropdownState` 内部持有 `ToggleState`，通过 `getSelection()` 返回引用访问选项/选中项/命中框，不重复转发选项与光标接口。

所有组件可通过一个头文件引入：

```cpp
#include "exftxui/exftxui.hpp"
```

### 组件总览

| 组件 | 状态 | 事件处理 | 渲染函数 | 说明 |
| --- | --- | --- | --- | --- |
| 选项列表 | `OptionListState` | `handleOptionListEvent` | `renderOptionList` | 垂直列表 / 单选（radio）/ 多选（checkbox） |
| 确认对话框 | `ConfirmDialogState` | `handleConfirmDialogEvent` | `renderConfirmDialog` | 横向选项，仅高光、无前缀 |
| 按钮 | `ButtonState` | `handleButtonEvent` | `renderButton` | 待消费的按下标记，支持禁用态 |
| 复选框 | `CheckboxState` | `handleCheckboxEvent` | `renderCheckbox` | 复用多选选项元素 `▣ / ☐` |
| 横向单选 | `ToggleState` | `handleToggleEvent` | `renderToggle` | 横向选项，仅高光、无前缀 |
| 单行输入框 | `InputState` | `handleInputEvent` | `renderInput` | UTF-8 光标与编辑，支持占位符，按布局宽度自动换行 |
| 滑块 | `SliderState` | `handleSliderEvent` | `renderSlider` | `[min, max]` 范围与步进 |
| 下拉框 | `DropdownState` | `handleDropdownEvent` | `renderDropdown` | 可展开的选项列表 |
| 折叠面板 | `CollapsibleState` | `handleCollapsibleEvent` | `renderCollapsible` | 带标题的展开/收起区域 |
| 进度条 | `ProgressBarState` | — | `renderProgressBar` | `[0, 1]` 进度与百分比 |

所有 `handle*Event` 函数只修改传入的状态对象，并在消费事件时返回 `true`。调用方负责将事件路由到当前聚焦的组件。

---

### OptionList（列表 / 单选 / 多选）

`OptionListState` 通过 `OptionMode` 区分三种模式：

- `OptionMode::choice`：普通可选列表，只有光标；
- `OptionMode::single`：单选按钮 `◉ / ○`，始终只有一项被选中；
- `OptionMode::multiple`：复选框 `▣ / ☐`，各项独立选中。

```cpp
#include "exftxui/Component/OptionList.hpp"
#include "exftxui/Event/OptionList.hpp"
#include "exftxui/State/OptionList.hpp"

std::vector<std::string> labels = {"Small", "Medium", "Large"};
exftxui::OptionListState list(exftxui::OptionMode::choice);
list.setEntries(labels);

exftxui::handleOptionListEvent(list, event);

// 激活结果与 ButtonState::consumePress() 同样的“待消费”模式（索引通过引用传出）：
int activated = -1;
if (list.consumeActivated(activated))
{
    const auto &entry = list.getEntry(activated);
    // 处理被激活的项
}

auto mask = list.checkedMask();   // single / multiple 的选择结果
list.setCheckedMask(mask);        // 从 mask 恢复选择状态，超出条目数的位会被忽略
ftxui::Element view = exftxui::renderOptionList(list) | ftxui::frame;
```

注意：`OptionListState` 的 `OptionEntry::label` 是指向 `setEntries()` 传入字符串的非拥有指针，调用方需要保证这些字符串的生命周期长于状态对象（且不要修改它们）。`entry.label` 可通过 `getEntry(i)` 读取，选择状态用 `checkedMask()` 检查。

事件行为（`handleOptionListEvent` 统一处理键盘与鼠标）：

- 键盘移动：`↑/↓`（及 `w/s`、`k/j`）移动光标，`Home/End` 跳到首尾；`handleOptionListMove` 仍保留，仅负责光标移动/滚轮/点击移动。
- `Space` / `Enter`：`choice` 模式下激活当前项；`single` / `multiple` 模式下切换当前项（单选会选中当前项，多选取反当前项）。
- 激活索引记录为待消费状态，调用 `consumeActivated(int &index)` 通过引用取出并清除（`isActivated()` / `clearActivated()` / `activateCursor()` 也可用）。
- 鼠标：左键点击某一行会移动光标，并在 `choice` 模式下激活该项、在 `single` / `multiple` 模式下切换该项；在行上滚动滚轮上下移动光标。

列表项使用 `WrappedText` 渲染（`wrappedtext()`），长标签在中英文混合时也能正确换行；需要滚动时可在外部套 `frame` / `yframe` 与 `vscroll_indicator`。

---

### ConfirmDialog（确认对话框）

对话框的选项**横向排列**，并会给当前的聚焦项增加高光。

```cpp
#include "exftxui/Component/ConfirmDialog.hpp"
#include "exftxui/Event/ConfirmDialog.hpp"

exftxui::ConfirmDialogState dialog("Delete file", {"Delete", "Cancel"});

bool consumed = exftxui::handleConfirmDialogEvent(dialog, event);

if (dialog.isConfirmed())
{
    const auto choice = dialog.getSelection().getSelectedLabel();
    // ...
    dialog.resetResult();
}
else if (dialog.isCancelled())
{
    dialog.resetResult();
}

ftxui::Element view = exftxui::renderConfirmDialog(dialog);
```

键盘与鼠标：

- `←/→`（及 `h/l`、`a/d`）、`Home/End` 移动高光，不会触发确认；
- `Enter/Space` 确认当前高亮选项；
- 鼠标左键按下并命中某个选项时，选中并确认它（结果仍通过 `isConfirmed()` / `getResult()` 获取）；

状态接口：

- 标题：`getTitle()/setTitle()`（标题为非拥有 `const char *`，字符串需长于状态对象）；
- 选项与光标：通过 `getSelection()` 获取内部 `ToggleState &` / `const ToggleState &`，使用 `size()`、`empty()`、`getEntry(i)`、`getSelectedLabel()`、`getSelected()`、`setSelected()`、`moveSelection()` 等接口；
- 便捷设置选项：`setOptions()`（设置选项并重置结果）；
- 结果：`getResult()`、`isConfirmed()`、`isCancelled()`、`isPending()`、`confirm()`、`cancel()`、`resetResult()`；
- 结果枚举：`ConfirmDialogResult { none, confirmed, cancelled }`。

`renderConfirmDialog(state)` 使用状态中的标题；`renderConfirmDialog(state, title)` 可显式覆盖标题。渲染结果只包含标题与横向选项行，自带 `border`，可再套 `center` / `dbox` 居中显示。

---

### 其他交互组件

#### Button

```cpp
exftxui::ButtonState button("Save");
button.focus();

if (exftxui::handleButtonEvent(button, event))
{
    if (button.consumePress())
    {
        // 执行点击动作
    }
}

ftxui::Element view = exftxui::renderButton(button);
```

- 键盘：聚焦时 `Enter` / `Space` 触发；鼠标：左键点击按钮区域触发并聚焦。
- 禁用状态：`button.setDisabled(true)`，渲染为 `dim`，不响应激活。
- 激活通过待消费的按下标记 `consumePress()` / `isPressed()` 表达，不需要回调。

#### Checkbox

```cpp
exftxui::CheckboxState checkbox("Word wrap", true);
checkbox.focus();
exftxui::handleCheckboxEvent(checkbox, event);
ftxui::Element view = exftxui::renderCheckbox(checkbox);
```

- 键盘 `Space` / `Enter`、鼠标左键点击整行均可切换。
- 渲染复用 `renderStateLessOption(OptionMode::multiple, ...)`。

#### Toggle（横向单选）

```cpp
exftxui::ToggleState toggle({"Small", "Medium", "Large"});
exftxui::handleToggleEvent(toggle, event);
ftxui::Element view = exftxui::renderToggle(toggle);
```

- 横向排列，仅当前选中项高光，无前缀。
- 键盘：`←/→`（及 `h/l`、`a/d`）、`Home/End`；鼠标：命中选择项的鼠标事件会选中该项。
- 选项以非拥有 `std::string_view` 保存，传入的字符串需长于状态对象（推荐字符串字面量或生命周期足够长的 `std::string`）。

#### Input（单行输入框）

```cpp
exftxui::InputState input("", "Type here...");
input.focus();
exftxui::handleInputEvent(input, event);
ftxui::Element view = exftxui::renderInput(input) | ftxui::border;
```

- 光标是 UTF-8 字节偏移，始终位于码点边界；支持全角/CJK 字符。
- 键盘：字符输入、`Backspace`/`Ctrl+H`、`Delete`、`←/→`、`Home/End`、`Ctrl+A/E`、`Ctrl/Alt+←/→`、`Alt+B/F`、`Ctrl+W` / `Alt+Backspace`（按词删除）、`Alt+D` / `DeleteAlt` / `DeleteCtrl`（向后删词）、`Ctrl+U`（删除光标前内容）。
- 鼠标：左键点击输入框内聚焦，并按点击所在行/列定位光标（考虑宽字符宽度）。
- 自动过滤控制字符（包括换行），保持逻辑上的单行输入；不消费 `Return` 和 `Tab`，便于外层表单/页面处理。
- 渲染时根据布局分配给输入框的宽度自动换行（规则与 `WrappedText` 一致：CJK 任意断行、英文按词断行、标点避头尾），高度随换行行数增长；元素可收缩（`flex_shrink_x = 1`），在 `hbox` 等布局中不会强行撑开一行。占位符同样按宽度换行。
- 状态使用 `box()` / `getBox()` 暴露整个换行区域的命中框；定高布局中可在外面套 `yframe`，光标带有 `focus` 标记，可自动滚动到可见区域。
- 输入内容由状态自己持有（`std::string`）；占位符是非拥有 `std::string_view`，传入的字符串需长于状态对象。

#### Slider

```cpp
exftxui::SliderState slider(50.0f, 0.0f, 100.0f, 5.0f);
exftxui::handleSliderEvent(slider, event);
ftxui::Element view = exftxui::renderSlider(slider);
```

- 数值为 `float`，始终钳制在 `[min, max]`，键盘按 `step` 增减。
- 键盘：`←/→`（`h/l`、`a/d`）、`↑/↓`（`k/j`、`w/s`）单步；`PageUp/PageDown` 十倍步进；`Home/End` 跳到边界。
- 鼠标：左键点击轨道按比例设置数值（对齐到 `step`）；按住拖动实时更新，松开结束（`isDragging()`）。
- `getRatio()` 返回 `[0, 1]` 比例，用于绘制。

#### Dropdown

```cpp
exftxui::DropdownState dropdown({"Alpha", "Beta", "Gamma"});
exftxui::handleDropdownEvent(dropdown, event);
ftxui::Element view = exftxui::renderDropdown(dropdown);
```

- 选项、已提交选中项与选项命中框由内部 `ToggleState` 持有，通过 `getSelection()` 引用访问；`DropdownState` 只额外管理展开状态、展开时高亮的 `cursor` 和标题命中框（`getCursor()`、`setCursor()`、`moveCursor()`）。
- 展开控制：`isOpen()`、`open()`、`close()`、`flip()`、`commit()`。
- 键盘：收起时 `Enter/Space/↓`（含 `j/s`）展开，`←/→`（`h/l`、`a/d`）循环切换已选项；展开时 `↑/↓`（`k/j`、`w/s`）移动高亮，`Home/End` 跳转，`Enter/Space` 提交并收起。`Esc` 目前未绑定，可调用 `close()` 收起且不提交。
- 鼠标：左键在标题上按下切换展开/收起；展开时左键点击某项提交并收起。松开鼠标（`Released`）不会触发状态切换，避免“刚打开就关闭”。
- 选项与 `ToggleState` 一样以非拥有 `std::string_view` 保存，传入的字符串需长于状态对象。

#### Collapsible

```cpp
exftxui::CollapsibleState section("Advanced settings", false);
section.focus();
exftxui::handleCollapsibleEvent(section, event);
ftxui::Element view = exftxui::renderCollapsible(section, content_element);
```

- 键盘 `Space` / `Enter` 或鼠标左键点击标题切换展开/收起。
- `renderCollapsible` 仅在展开时显示传入的内容元素；`renderCollapsibleHeader` 可单独渲染标题。

#### ProgressBar

```cpp
exftxui::ProgressBarState progress(0.42);
progress.advance(0.05);
progress.reset();
progress.complete();
ftxui::Element view = exftxui::renderProgressBar(progress);
```

- 进度值为 `float`，`ProgressBarState` 原样保存（不做钳制）；`renderStateLessProgressBar` 绘制时将进度条比例钳制在 `[0, 1]`，`renderProgressBar` 的百分比文本按存储值四舍五入显示。
- 无交互事件，纯展示组件。

---

### 元素层与 WrappedText

`include/exftxui/Element/` 提供无状态的原子渲染函数：

| 函数 | 说明 |
| --- | --- |
| `wrappedtext(std::string_view)` | CJK 感知换行文本元素 |
| `getStateLessOptionPrefix(mode, checked, focused)` | 返回选项前缀：`> `、`◉ / ○`、`▣ / ☐` |
| `renderStateLessOption(mode, label, checked, focused)` | 渲染单个选项行 |
| `renderStateLessButton(label, focused, disabled)` | 渲染高亮按钮标签（无前缀） |
| `renderStateLessInput(content, cursor, placeholder, focused)` | 渲染输入内容与光标（按分配宽度自动换行） |
| `renderStateLessSlider(ratio, focused)` | 渲染滑块条 |
| `renderStateLessProgressBar(progress)` | 渲染进度条 |

`WrappedText` 相比 `ftxui::text()` 仅按 `\n` 分行，额外支持：

- 中文等全角字符可以在任意两字之间断行；
- 英文单词保持完整，在空格处断行（单个单词超宽时硬切分）；
- 句号、逗号、右括号等闭合标点不出现在行首，左括号等开启标点不留在行尾；
- 软换行处的空格会被丢弃。

### 鼠标支持

所有可交互组件（`OptionList`、`ConfirmDialog`、`Button`、`Checkbox`、`Toggle`、`Input`、`Slider`、`Dropdown`、`Collapsible`）在渲染时通过 `ftxui::reflect()` 把命中区域写回状态对象（`box()` / `entryBox()` / `rowBox()` / `headerBox()` 等），因此同一套 `handle*Event` 同时接受键盘和 `ftxui::Event::Mouse` 事件。

- **必须在分发鼠标事件前至少渲染过一帧**，命中框才会被填充；未渲染时所有命中框为空，鼠标事件会被忽略。
- 组件只响应事件坐标落在自身命中框内的操作，点击外部返回 `false`。
- 交互统一使用左键 `Mouse::Left` + `Mouse::Pressed` 判定命中；例外是 `Toggle`，命中选项的任意鼠标事件都会选中该项（`ConfirmDialog` 仍要求左键按下才确认）。`Mouse::Released` 仅用于结束滑块拖拽，不会触发按钮、下拉框等的额外动作。
- 鼠标辅助函数位于 `exftxui/Helper/Mouse.hpp`：`getMouse(event)`、`isMouseWheel(event)`、`isLeftMousePress(event)`、`isMouseInside(event, box)`、`isLeftPressInside(event, box)`。
- 键盘辅助函数位于 `exftxui/Helper/KeyBoard.hpp`：`isKeyConfirm`（`Return`）、`isKeyPress`（`Return` / `Space`）、`isKeyExit`（`Escape`）、`isKeyLeft/Right/Up/Down`（方向键并分别兼容 `h/l`、`a/d`、`k/j`、`w/s`）。
- 盒子尺寸辅助函数位于 `exftxui/Helper/Box.hpp`：`getBoxWidth(box)`、`getBoxHeight(box)`。

### 使用约定

1. 状态对象由调用方持有；渲染函数只读取语义状态（同时更新用于鼠标命中的几何缓存）。
2. 事件处理函数只修改传入的状态对象，返回事件是否被消费；需要业务结果的交互采用待消费模式：Button 用 `consumePress()`，OptionList 用 `consumeActivated(int &)`，ConfirmDialog 用 `getResult()` / `resetResult()`。
3. 聚焦状态通过 `isFocused()` / `setFocused()` / `focus()` / `blur()` 访问，只影响外观；事件处理函数不强制检查聚焦状态。
4. 输入框不消费 `Return` 与 `Tab`；其余按键语义见各组件说明。
5. 除 `InputState` 的输入内容（`std::string`）外，组件状态保存的标签、标题与占位符均为非拥有视图（`const char *` 或 `std::string_view`）：`ButtonState`、`CheckboxState`、`CollapsibleState`、`ConfirmDialogState` 存储 `const char *`，`ToggleState`、`DropdownState`、`ConfirmDialogState` 的选项、`InputState` 的占位符及 `OptionListState` 的标签存储 `std::string_view` / 指针。传入的字符串必须长于状态对象，推荐使用字符串字面量或生命周期足够长的 `std::string`。

### 构建

要求 CMake ≥ 3.25、C++20，FTXUI 以子模块形式位于 `thirdparty/FTXUI`。

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

库目标为 `exftxui::exftxui`（静态库，公开链接 `ftxui::ftxui`，并导出 `include/` 目录）。在自己的项目中使用时，链接该目标并引入头文件即可：

```cmake
add_subdirectory(path/to/EXFTXUI)
target_link_libraries(your_target PRIVATE exftxui::exftxui)
```

---

## English

EXFTXUI is a redesign and enhancement of FTXUI's component model: component state is externalized into explicit state objects, rendering is done by stateless functions, and a set of common components and interaction improvements is included.

### Design

Every component is split into four layers:

| Layer | Directory | Responsibility |
| --- | --- | --- |
| State | `include/exftxui/State/` | Explicit state objects (e.g. `OptionListState`, `ConfirmDialogState`) owning all mutable data and pure state transitions. |
| Element | `include/exftxui/Element/` | Stateless element builders for atomic widgets (e.g. `renderStateLessOption`, `renderStateLessButton`, `wrappedtext`). |
| Event | `include/exftxui/Event/` | Pure event transitions: `handleXxxEvent(state, event) -> bool`, returning whether the event was consumed. |
| Component | `include/exftxui/Component/` | Stateless views combining a state object with element builders (e.g. `renderOptionList`, `renderConfirmDialog`). |
| Helper | `include/exftxui/Helper/` | Shared helpers: keyboard predicates (`isKeyLeft/Right/Up/Down`, `isKeyPress`, ...), mouse predicates (`isLeftMousePress`, `isLeftPressInside`, ...) and box sizing (`getBoxWidth/Height`). |

Because state is owned explicitly by the caller:

- rendering is a pure function of the state and composes naturally into any FTXUI layout;
- event handling only mutates the passed-in state, so it is unit-testable without a terminal;
- there is no hidden `ftxui::Component` callback or lifetime machinery;
- composite states compose by reference: `ConfirmDialogState` and `DropdownState` embed a `ToggleState` and expose it through `getSelection()` instead of duplicating option/cursor APIs.

Include everything at once:

```cpp
#include "exftxui/exftxui.hpp"
```

### Components at a glance

| Component | State | Event handler | Renderer | Description |
| --- | --- | --- | --- | --- |
| Option list | `OptionListState` | `handleOptionListEvent` | `renderOptionList` | Vertical list / single-select (radio) / multi-select (checkbox) |
| Confirm dialog | `ConfirmDialogState` | `handleConfirmDialogEvent` | `renderConfirmDialog` | Horizontal options, highlight-only, no prefix |
| Button | `ButtonState` | `handleButtonEvent` | `renderButton` | Pending press flag, disabled state |
| Checkbox | `CheckboxState` | `handleCheckboxEvent` | `renderCheckbox` | Reuses the `▣ / ☐` option element |
| Toggle | `ToggleState` | `handleToggleEvent` | `renderToggle` | Horizontal single-select, highlight-only |
| Text input | `InputState` | `handleInputEvent` | `renderInput` | UTF-8 aware cursor/editing, placeholder, auto-wraps to layout width |
| Slider | `SliderState` | `handleSliderEvent` | `renderSlider` | `[min, max]` range with step |
| Dropdown | `DropdownState` | `handleDropdownEvent` | `renderDropdown` | Expandable selection list |
| Collapsible | `CollapsibleState` | `handleCollapsibleEvent` | `renderCollapsible` | Expandable section with header |
| Progress bar | `ProgressBarState` | — | `renderProgressBar` | `[0, 1]` progress with percentage |

All `handle*Event` functions mutate only the passed-in state object and return `true` when they consume the event. The application routes events to the currently focused component.

---

### OptionList (list / radio / checkbox)

`OptionListState` supports three modes via `OptionMode`:

- `OptionMode::choice`: plain selectable entries with only a cursor;
- `OptionMode::single`: radio buttons `◉ / ○`, exactly one entry checked;
- `OptionMode::multiple`: checkboxes `▣ / ☐`, entries checked independently.

```cpp
#include "exftxui/Component/OptionList.hpp"
#include "exftxui/Event/OptionList.hpp"
#include "exftxui/State/OptionList.hpp"

std::vector<std::string> labels = {"Small", "Medium", "Large"};
exftxui::OptionListState list(exftxui::OptionMode::choice);
list.setEntries(labels);

exftxui::handleOptionListEvent(list, event);

// Activation uses the same pending-result pattern as ButtonState::consumePress();
// the activated index is passed out by reference:
int activated = -1;
if (list.consumeActivated(activated))
{
    const auto &entry = list.getEntry(activated);
    // handle the activated entry
}

auto mask = list.checkedMask();   // selection result for single / multiple
list.setCheckedMask(mask);        // restore selection from a mask; bits beyond the entry count are ignored
ftxui::Element view = exftxui::renderOptionList(list) | ftxui::frame;
```

Note: `OptionListState::OptionEntry::label` is a non-owning pointer into the strings passed to `setEntries()`. Keep those strings alive for at least as long as the state (and do not modify them). Use `getEntry(i)` to read entries and `checkedMask()` to inspect selection state.

Event behavior (`handleOptionListEvent` unifies keyboard and mouse):

- Keyboard movement: `Up/Down` (and `w/s`, `k/j`) move the cursor; `Home/End` jump to the ends. `handleOptionListMove` remains available for cursor movement, wheel and click-to-move only.
- `Space` / `Enter`: activate the current entry in `choice` mode; toggle the current entry in `single` / `multiple` mode (selecting it for radio, flipping it for checkbox).
- The activated index is stored as pending state and taken out by reference with `consumeActivated(int &index)` (`isActivated()`, `clearActivated()` and `activateCursor()` are also available).
- Mouse: a left click on a row moves the cursor to it, then activates it in `choice` mode or toggles it in `single` / `multiple` mode; the mouse wheel over a row moves the cursor up/down by one entry.

Entries are rendered with `WrappedText` (`wrappedtext()`), so long mixed CJK/Latin labels wrap correctly. Wrap the result in `frame` / `yframe` and `vscroll_indicator` for scrolling.

---

### ConfirmDialog

Dialog options are laid out **horizontally**. Only the focused option is highlighted.

```cpp
#include "exftxui/Component/ConfirmDialog.hpp"
#include "exftxui/Event/ConfirmDialog.hpp"

exftxui::ConfirmDialogState dialog("Delete file", {"Delete", "Cancel"});

bool consumed = exftxui::handleConfirmDialogEvent(dialog, event);

if (dialog.isConfirmed())
{
    const auto choice = dialog.getSelection().getSelectedLabel();
    // ...
    dialog.resetResult();
}
else if (dialog.isCancelled())
{
    dialog.resetResult();
}

ftxui::Element view = exftxui::renderConfirmDialog(dialog);
```

Keyboard and mouse:

- `Left/Right` (and `h/l`, `a/d`), `Home/End` move the highlight and never trigger confirmation;
- `Enter/Space` confirm the highlighted option;
- a left mouse press on an option selects and confirms it (the result is still read via `isConfirmed()` / `getResult()`);
- `Esc` is currently not handled by `handleConfirmDialogEvent`; call `state.cancel()` to set the cancelled result explicitly.

State API:

- title: `getTitle()/setTitle()` (the title is a non-owning `const char *`; the string must outlive the state);
- options and cursor: `getSelection()` returns a reference to the embedded `ToggleState` (`size()`, `empty()`, `getEntry(i)`, `getSelectedLabel()`, `getSelected()`, `setSelected()`, `moveSelection()`, ...);
- convenience option setter: `setOptions()` (sets the entries and resets the result);
- result: `getResult()`, `isConfirmed()`, `isCancelled()`, `isPending()`, `confirm()`, `cancel()`, `resetResult()`;
- result enum: `ConfirmDialogResult { none, confirmed, cancelled }`.

`renderConfirmDialog(state)` uses the title stored in the state; `renderConfirmDialog(state, title)` overrides it explicitly. The rendered element contains only the title and the option row and includes a `border`; wrap it in `center` / `dbox` to center it.

---

### Other interactive components

#### Button

```cpp
exftxui::ButtonState button("Save");
button.focus();

if (exftxui::handleButtonEvent(button, event))
{
    if (button.consumePress())
    {
        // perform action
    }
}

ftxui::Element view = exftxui::renderButton(button);
```

- Keyboard: `Enter` / `Space` activate; mouse: left click inside the button activates and focuses it.
- Disabled state: `button.setDisabled(true)` renders dimmed and ignores activation.
- Activation is a pending press flag consumed via `consumePress()` / `isPressed()`; no callback is required.

#### Checkbox

```cpp
exftxui::CheckboxState checkbox("Word wrap", true);
checkbox.focus();
exftxui::handleCheckboxEvent(checkbox, event);
ftxui::Element view = exftxui::renderCheckbox(checkbox);
```

- `Space` / `Enter` or a left click anywhere on the row toggles it.
- Rendering reuses `renderStateLessOption(OptionMode::multiple, ...)`.

#### Toggle (horizontal single-select)

```cpp
exftxui::ToggleState toggle({"Small", "Medium", "Large"});
exftxui::handleToggleEvent(toggle, event);
ftxui::Element view = exftxui::renderToggle(toggle);
```

- Horizontal layout, highlight-only, no prefix.
- Keyboard: `Left/Right` (and `h/l`, `a/d`), `Home/End`; mouse: any mouse event hitting an entry selects it.
- Entries are stored as non-owning `std::string_view`s; the strings must outlive the state (prefer string literals or long-lived `std::string`s).

#### Input (single-line text input)

```cpp
exftxui::InputState input("", "Type here...");
input.focus();
exftxui::handleInputEvent(input, event);
ftxui::Element view = exftxui::renderInput(input) | ftxui::border;
```

- The cursor is a byte offset into UTF-8 content and always sits on a code point boundary (CJK/fullwidth aware).
- Keyboard: character input, `Backspace`/`Ctrl+H`, `Delete`, `Left/Right`, `Home/End`, `Ctrl+A/E`, `Ctrl/Alt+Left/Right`, `Alt+B/F`, `Ctrl+W` / `Alt+Backspace` (delete previous word), `Alt+D` / `DeleteAlt` / `DeleteCtrl` (delete next word), `Ctrl+U` (delete before cursor).
- Mouse: left click inside the box focuses it and places the cursor at the clicked row/column (accounting for wrapped lines and wide-character widths).
- Control characters (including newlines) are filtered out to keep the logical input single-line; `Return` and `Tab` are not consumed, allowing a surrounding form/page to handle them.
- At render time the text wraps to the width assigned by the surrounding layout, using the same rules as `WrappedText` (CJK breaks anywhere, Latin words break at spaces, punctuation is kept off line starts/ends), and the element's height grows with the wrapped lines. The element is shrinkable (`flex_shrink_x = 1`), so it adapts inside `hbox`/bordered layouts instead of forcing a wider row. The placeholder wraps the same way.
- The state exposes the whole wrapped area as its hit box via `box()` / `getBox()`; in a fixed-height layout wrap it in `yframe` — the cursor carries the `focus` marker, so the view scrolls to keep it visible.
- The state owns the input content (`std::string`); the placeholder is a non-owning `std::string_view`, so the string passed to it must outlive the state.

#### Slider

```cpp
exftxui::SliderState slider(50.0f, 0.0f, 100.0f, 5.0f);
exftxui::handleSliderEvent(slider, event);
ftxui::Element view = exftxui::renderSlider(slider);
```

- Values are `float`, always clamped to `[min, max]`; keyboard moves by `step`.
- Keyboard: `Left/Right` (`h/l`, `a/d`), `Up/Down` (`k/j`, `w/s`) one step; `PageUp/PageDown` ten steps; `Home/End` jump to bounds.
- Mouse: left click on the track sets a proportional value (snapped to `step`); dragging updates until release (`isDragging()`).
- `getRatio()` returns the `[0, 1]` fraction used for rendering.

#### Dropdown

```cpp
exftxui::DropdownState dropdown({"Alpha", "Beta", "Gamma"});
exftxui::handleDropdownEvent(dropdown, event);
ftxui::Element view = exftxui::renderDropdown(dropdown);
```

- Entries, the committed selection and entry hit boxes are held by the embedded `ToggleState`, accessed by reference through `getSelection()`; `DropdownState` only adds the open/closed state, the highlight `cursor` used while open (`getCursor()`, `setCursor()`, `moveCursor()`), and the header hit box.
- Open state control: `isOpen()`, `open()`, `close()`, `flip()`, `commit()`.
- Keyboard: when closed, `Enter/Space/Down` (including `j/s`) open the list and `Left/Right` (`h/l`, `a/d`) cycle the committed selection; when open, `Up/Down` (`k/j`, `w/s`) move the highlight, `Home/End` jump, `Enter/Space` commit and close. `Esc` is currently unbound; call `close()` to close without committing.
- Mouse: a left press on the header toggles the list; while open, a left click on an entry commits it and closes the list. Mouse release (`Released`) never changes state, so opening the list does not immediately close it again.
- Like `ToggleState`, entries are stored as non-owning `std::string_view`s; the strings must outlive the state.

#### Collapsible

```cpp
exftxui::CollapsibleState section("Advanced settings", false);
section.focus();
exftxui::handleCollapsibleEvent(section, event);
ftxui::Element view = exftxui::renderCollapsible(section, content_element);
```

- `Space` / `Enter` or a left click on the header toggles expansion.
- `renderCollapsible` only shows the supplied content while expanded; `renderCollapsibleHeader` renders the header alone.

#### ProgressBar

```cpp
exftxui::ProgressBarState progress(0.42);
progress.advance(0.05);
progress.reset();
progress.complete();
ftxui::Element view = exftxui::renderProgressBar(progress);
```

- Progress is a `float` stored as-is by `ProgressBarState` (no clamping in the state); `renderStateLessProgressBar` clamps the bar ratio to `[0, 1]` when drawing, and `renderProgressBar` rounds the percentage text from the stored value.
- Non-interactive display component.

---

### Elements and WrappedText

`include/exftxui/Element/` provides stateless primitive renderers:

| Function | Description |
| --- | --- |
| `wrappedtext(std::string_view)` | CJK-aware wrapped text element |
| `getStateLessOptionPrefix(mode, checked, focused)` | Option prefix: `> `, `◉ / ○`, `▣ / ☐` |
| `renderStateLessOption(mode, label, checked, focused)` | Single option row |
| `renderStateLessButton(label, focused, disabled)` | Highlighted button label (no prefix) |
| `renderStateLessInput(content, cursor, placeholder, focused)` | Input content and cursor (auto-wraps to assigned width) |
| `renderStateLessSlider(ratio, focused)` | Slider bar |
| `renderStateLessProgressBar(progress)` | Progress bar |

Unlike `ftxui::text()`, which splits lines only on `\n`, `WrappedText` adds:

- CJK/fullwidth characters can break between any two characters;
- Latin words stay together and break at spaces (hard-split when a single word is wider than the line);
- closing punctuation does not start a line and opening punctuation does not end a line;
- spaces at soft line breaks are dropped.

### Mouse support

Every interactive component (`OptionList`, `ConfirmDialog`, `Button`, `Checkbox`, `Toggle`, `Input`, `Slider`, `Dropdown`, `Collapsible`) records its hit box(es) into the state object during rendering via `ftxui::reflect()` (`box()` / `entryBox()` / `rowBox()` / `headerBox()` accessors). The same `handle*Event` functions therefore accept both keyboard events and `ftxui::Event::Mouse`.

- **Render at least one frame before dispatching mouse events** so hit boxes are populated; before the first render all boxes are empty and mouse events are ignored.
- Components only consume clicks whose coordinates fall inside their own hit box; clicks outside return `false`.
- Interaction uses left button `Mouse::Left` + `Mouse::Pressed` for hit detection; the exception is `Toggle`, where any mouse event hitting an entry selects it (`ConfirmDialog` still requires a left press to confirm). `Mouse::Released` is only used to finish a slider drag and does not trigger buttons, dropdown toggles, etc.
- Mouse helpers live in `exftxui/Helper/Mouse.hpp`: `getMouse(event)`, `isMouseWheel(event)`, `isLeftMousePress(event)`, `isMouseInside(event, box)`, `isLeftPressInside(event, box)`.
- Keyboard helpers live in `exftxui/Helper/KeyBoard.hpp`: `isKeyConfirm` (`Return`), `isKeyPress` (`Return` / `Space`), `isKeyExit` (`Escape`), and `isKeyLeft/Right/Up/Down` (arrow keys, also matching `h/l`, `a/d`, `k/j`, `w/s` respectively).
- Box helpers live in `exftxui/Helper/Box.hpp`: `getBoxWidth(box)`, `getBoxHeight(box)`.

### Conventions

1. State objects are owned by the caller; render functions read semantic state only (while updating the geometry cache used for mouse hit-testing).
2. Event handlers mutate only the passed-in state and return whether they consumed the event; interactions with business results use a pending-consumption pattern: `consumePress()` for Button, `consumeActivated(int &)` for OptionList, and `getResult()` / `resetResult()` for ConfirmDialog.
3. Focus state is accessed through `isFocused()` / `setFocused()` / `focus()` / `blur()` and is visual only; handlers do not require the focused flag to be set.
4. The input does not consume `Return` or `Tab`; other key semantics are documented per component.
5. Except for `InputState`'s content (`std::string`), labels, titles and placeholders stored in state objects are non-owning views (`const char *` or `std::string_view`): `ButtonState`, `CheckboxState`, `CollapsibleState` and `ConfirmDialogState` store `const char *`; `ToggleState`, `DropdownState` and `ConfirmDialogState` options, `InputState`'s placeholder, and `OptionListState` labels store `std::string_view` / pointers. Passed strings must outlive the state — prefer string literals or long-lived `std::string`s.

### Building

Requires CMake ≥ 3.25 and C++20. FTXUI is vendored as a submodule under `thirdparty/FTXUI`.

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

The library target is `exftxui::exftxui` (static library, publicly links `ftxui::ftxui`, exports `include/`). To use it from another CMake project:

```cmake
add_subdirectory(path/to/EXFTXUI)
target_link_libraries(your_target PRIVATE exftxui::exftxui)
```
