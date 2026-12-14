# 团队协同开发流程指南（CONTRIBUTING）

本仓库服务于 3 人课程研究小组，目标是**低门槛、零覆盖冲突、口径高度统一**。所有成员（无论是否熟悉 Git，或是否使用 AI 辅助写作）均遵循以下轻量流程。

---

## 一、核心原则（四条铁律）

1. **纯文本为单一事实源（Source of Truth）**：所有论证修改、文献笔记、价格台账、PPT 大纲和讲稿都在 `.md` / `.csv` 中协作；**禁止多人同时修改同一个 `.docx` 或 `.pptx` 二进制文件**。最终演示稿在文本定稿后由指定成员统一排版导出。
2. **`main` 分支保持稳定可用**：不在 `main` 上直接推送半成品；每项任务从 `main` 切短分支，通过 **Pull Request（PR）** 经至少 1 位队友核对后 `Squash and merge`。
3. **公开库严守隐私与版权边界**：禁止上传任何论文 PDF、付费研报原文、含成员真实姓名/学号/邮箱的邮件或截图。所有公开记录统一使用 GitHub ID 或角色代号（如 `成员 A/B/C`）。
4. **证据口径不过界**：所有提交须满足 [`AGENTS.md`](AGENTS.md) 中的学术边界规则（合约价/现货价/零售价不混用、不做未识别的因果归因、区分论文结论与本组综合分析）。

---

## 二、标准协同工作流（5 步走）

### 第 1 步：在 Issues 认领任务
进入 GitHub 仓库的 **Issues**，从已有任务中认领或按模板新建一个明确的小任务（例如：`[Data] 补录 2 款 DDR5 内存 10–11 月零售价`），在右侧 `Assignees` 分配给自己。

### 第 2 步：同步最新 `main` 并切出任务分支
```bash
git checkout main
git pull origin main
git checkout -b <type>/<short-topic>
```
**分支命名约定**：
- `docs/<topic>`：修订论证稿、导师反馈、文献笔记、Q&A（例：`docs/paper-01-notes`）
- `data/<topic>`：录入硬件价格或核验财报/行业证据（例：`data/ssd-price-log`）
- `slides/<topic>`：编写 PPT 大纲或逐页讲稿（例：`slides/p4-p6-script`）
- `chore/<topic>`：调整仓库规范或模板（例：`chore/update-readme`）

### 第 3 步：本地修改与自检
- 若涉及数据或文献引用，同步更新 [`data/evidence_ledger.md`](data/evidence_ledger.md)。
- 若使用 AI 工具辅助改写或查资料，请先让 AI 阅读仓库根目录的 [`AGENTS.md`](AGENTS.md)。

### 第 4 步：按规范提交并推送
```bash
git status
git add <你修改的文件>
git commit -m "<type>: <一句中文说清改了什么>"
git push -u origin <你的分支名>
```
**Commit 前缀约定**：
- `docs:` 论证、文献笔记、Q&A、导师反馈
- `data:` 价格台账与外部证据更新
- `slides:` PPT 大纲、讲稿与最终稿
- `chore:` 目录、模板、`.gitignore` 等维护

### 第 5 步：发起 PR 并互审合入
1. 在 GitHub 点击 **Compare & pull request**，填写 PR 模板中的自检项（尤其是**隐私脱敏**与**证据口径自检**），关联对应 Issue（如 `Closes #2`）。
2. 指定至少 1 位队友 Review，重点检查：
   - 是否混用不同价格层级或不同产品线（HBM / DDR / NAND / GPU）；
   - 是否把论文主张、行业预测或本组推论混为一谈；
   - 是否意外带入实名、PDF 或未经核实的数字。
3. 审核通过后点击 **Squash and merge** 并删除已合入的临时分支。

---

## 三、零命令行上手方式（适合不习惯终端的队友）

若只需修改 Markdown 文档或 CSV 数据，可直接：
1. 在 GitHub 网页打开目标文件 → 点击右上角铅笔图标（Edit）修改；
2. 提交时选择 **“Create a new branch for this commit and start a pull request”**（不要直接 commit 到 `main`）；
3. 填写 PR 自检清单并 `@` 队友审核即可。

---

## 四、成员首次克隆配置提醒

1. **保护个人邮箱隐私**：建议在 GitHub Settings → Emails 开启 *Keep my email addresses private*，并在本地仓库单独设置提交身份：
   ```bash
   git config user.name "<你的GitHub用户名>"
   git config user.email "<你的GitHub-noreply邮箱>"
   ```
2. **补齐本地文献**：查看 [`literature/README.md`](literature/README.md)，自行下载 3 篇核心论文 PDF 放入本地 `literature/`（会被 `.gitignore` 自动忽略，不会误传）。
