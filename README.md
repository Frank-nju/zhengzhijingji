# 从硬件价格看 AI 基础设施扩张的政治经济学

> 《政治经济学原理》课程深度汇报协同仓库（**30 分钟主讲 / 24 页逐字稿 · 含 27 分钟剪裁与 3 道加时讨论** · 资本积累 · 产能配置 · 收益分配 · 逐篇中国语境批判核查）

## 项目简介

本项目以 2025–2026 年**内存（DRAM）与固态硬盘（SSD）**价格变化与分化为现实切口，围绕**三篇英文期刊论文的比较阅读**展开，结合 2025–2026 一手 SEC 财报（Alphabet、Amazon、Microsoft、Meta、Micron、阿里巴巴、万国数据）、英国 CMA 公共云最终报告、DeepSeek-V3 技术报告、中国算力政策原文及 61 条固定型号京东公开价格记录（5 组严格同款详情页配对），探讨以下核心问题：

> **在 AI 基础设施扩张中，谁能优先拿到算力与硬件供给，谁能自由选择或退出平台，设备投入无法收回时谁承担损失？三篇英文政治经济学论文各有何贡献与边界，其涉华论述与中国经验又应如何批判性核查与采纳？**

---

## 仓库目录导航（唯一事实源）

### 1. 演示大纲与逐字讲稿（可直接排练与制图）

| 路径 | 用途 | 当前状态 |
| :--- | :--- | :--- |
| [`slides/outline_24p.md`](slides/outline_24p.md) | **唯一主大纲（24 页 / 30 分钟主讲，三人各 ~10 分钟）**，含页脚数据底稿、27 分钟剪裁线与 3 道加时讨论题 | **主线定稿** |
| [`slides/script.md`](slides/script.md) | **24 页完整逐字讲稿**（1-to-1 对应 `outline_24p.md`，含制图提词块与自然衔接） | **主线定稿** |
| [`slides/outline_20p.md`](slides/outline_20p.md) · [`slides/outline_12p.md`](slides/outline_12p.md) | 历史 19 页 / 12 页迭代版本（已修正历史笔误并标注归档跳转） | 已归档 |

### 2. 论证主稿与文献精读

| 路径 | 用途 | 当前状态 |
| :--- | :--- | :--- |
| [`docs/argument.md`](docs/argument.md) | **核心论证主稿（合拢统一版）**，对齐 24 页主线与全仓 `[1]–[25]` 编号 | **主线定稿** |
| [`docs/literature_notes/paper_cards.md`](docs/literature_notes/paper_cards.md) | 三篇核心英文论文单篇精读卡 + 《政治经济学原理》五大概念精准映射表 | 定稿就绪 |
| [`docs/literature_notes/china_review.md`](docs/literature_notes/china_review.md) | **三篇论文涉华原文与脚注逐条核查**（阿里云、DeepSeek-V3、微软亚洲研究院、2017/2023/2025 政策、万国数据 93.0%/75.5%） | 定稿就绪 |
| [`docs/literature_notes/supply_and_access.md`](docs/literature_notes/supply_and_access.md) | **供货与迁移一手研究札记**（美光 FY25/FY26 量价分化与 \$127.5 亿保证金、英国 CMA 附录 I、四大云商现金流与微软跨财年复算、Amazon 折旧调整） | 定稿就绪 |
| [`docs/literature_notes/comparison_matrix.md`](docs/literature_notes/comparison_matrix.md) | 三篇核心论文跨文本比较矩阵与互文节点 | 已更新对齐 |
| [`docs/literature_notes/reading_guide.md`](docs/literature_notes/reading_guide.md) | 课堂阅读导引（印刷/在线版页码对照与两条反例检验路径） | 已更新对齐 |
| [`docs/china_critical_analysis.md`](docs/china_critical_analysis.md) | 批判采纳英文论文对中国的观点（综合分析与 Q&A 宏观制度背景补充） | 定稿就绪 |
| [`docs/qa_prep.md`](docs/qa_prep.md) | **课堂反驳与 Q&A 备答清单**（四大经典反驳 + 三篇涉华核查 Q&A + 四大延伸追问 Q8–Q11） | 定稿就绪 |
| [`docs/advisor_consultation.md`](docs/advisor_consultation.md) | 选题咨询记录、导师反馈与定稿自查清单 | 已更新 |
| [`docs/deep_research_report.md`](docs/deep_research_report.md) | 早期多源深度研究归档（文首已附 2026-12-14 五项勘误与口径核对表） | 已归档 |

### 3. 统一证据台账与一手数据集

| 路径 | 用途 | 当前状态 |
| :--- | :--- | :--- |
| [`data/evidence_ledger.md`](data/evidence_ledger.md) | **全仓唯一证据台账**：主线一手核验 `[1]–[25]` + Q&A 延伸备查 `[Q1]–[Q5]` | **统一编号定稿** |
| [`data/hardware_prices.csv`](data/hardware_prices.csv) | 61 条 2025–2026 中国京东（经什么值得买收录）固定型号公开标价记录（40 详情页核验 + 21 待复核卡片） | 已核验 |
| [`data/price_pairs.csv`](data/price_pairs.csv) | **5 组严格同款同规格详情页核验配对表**（含行号与首末链接，严禁跨型号串联） | 一手复算完成 |
| [`data/infrastructure_cashflows.csv`](data/infrastructure_cashflows.csv) | **四大集团 2025/2026 自然年 1–9 月精确百万美元现金流原数**（OCF、购建付现与 `B/A` 比值） | SEC 一手复算完成 |
| [`data/hyperscalers_capex_2025_2026.csv`](data/hyperscalers_capex_2025_2026.csv) | 四大云商 9M 2026 购建付现、`OCF − 购建付现`、\$1.016 万亿未起租租约、分部营业利润与美光 FY26 对照 | SEC 一手复算完成 |
| [`data/README.md`](data/README.md) | 四份 CSV 字段定义、配对规则与会计口径红线 | 已更新 |
| [`literature/README.md`](literature/README.md) | 三篇核心期刊官方 DOI 与本地 PDF 存放约定（PDF 已 `.gitignore`） | 已就绪 |
| [`CONTRIBUTING.md`](CONTRIBUTING.md) · [`AGENTS.md`](AGENTS.md) | Git 协同规范与 AI 辅助五条学术红线约束 | 全体必读 |

---

## 三篇核心文献（导师已确认锁定为主体）

1. **van der Vlist, F., Helmond, A., & Ferrari, F. (2024).** *Big AI: Cloud infrastructure dependence and the industrialisation of artificial intelligence.* Big Data & Society, 11(1), 1–16. ([DOI](https://doi.org/10.1177/20539517241232630))
2. **Tan, J. S., & Thelen, K. (2026).** *Cloud Capitalism and the AI Transition.* Politics & Society, 54(2), 184–214. ([DOI](https://doi.org/10.1177/00323292251396395) ｜ [MIT Open Access](https://hdl.handle.net/1721.1/164969))
3. **Goodell Ugalde, E. (2026).** *Beyond techno-feudalism: A monopoly-capital analysis of artificial intelligence investment.* Capital & Class, OnlineFirst. ([DOI](https://doi.org/10.1177/03098168261448192))

---

## 当前里程碑进度

- [x] 完成三篇核心文献通读、单篇精读卡、比较矩阵与课堂阅读导引
- [x] 完成导师反馈确认（27 分钟+ 时长、锁定三篇核心论文、批判采纳英文论文对中国的观点）
- [x] 完成全量一手实证核验（四大云商 + 美光 + 阿里 + 万国数据 SEC 报表、英国 CMA 附录 I、DeepSeek-V3 技术报告、微软亚洲研究院与国内算力政策原文、61 条固定型号京东价格记录与 5 组严格同款配对）
- [x] 完成 `main` 与 30 分钟深研支线二合一合拢：统一全仓证据编号（`[1]–[25]` + `[Q1]–[Q5]`）、修正五项口径/单位细节、定稿 24 页主大纲（[`slides/outline_24p.md`](slides/outline_24p.md)）与完整逐字稿（[`slides/script.md`](slides/script.md)）
- [ ] **下一阶段（排练与制图）**：按 [`slides/script.md`](slides/script.md) 分工试讲计时（目标 10/20/30 分钟节点），基于 `data/*.csv` 绘制规范图表并组装最终 24 页演示文稿

---

## 隐私与版权声明

本仓库为 **Public 公开仓库**：所有论文 PDF（`literature/*.pdf`）、原始未脱敏归档（`archive/`）与二进制办公中间稿均已通过 `.gitignore` 排除；协同提交严禁写入成员实名、学号、私人邮箱或受版权保护附件。
