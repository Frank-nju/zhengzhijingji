# 从硬件价格看 AI 基础设施扩张的政治经济学

> 《政治经济学原理》课程深度汇报协同仓库（**18 页 / 29 分钟融合终稿 · 三篇英文顶刊比较阅读为主体** · 资本积累 · 产能配置 · 收益分配）

## 项目简介

本项目以 2025–2026 年**内存（DDR5）与固态硬盘（SSD）**价格变化与分化为现实切口，回归课堂规范的**三篇英文顶刊论文比较阅读**，辅以精炼的 2026 一手 SEC 财报（Alphabet、Amazon、Microsoft、Meta、Micron）、英国 CMA 公共云最终报告与固定型号京东公开价格记录作为现实注脚，探讨以下核心问题：

> **当人工智能演变为超大规模物理基础设施扩张，究竟是谁在主导这些硬件资本的投资、控制权与风险分配？三篇不同视角的英文政治经济学论文各自揭示了哪些机制，又如何回归《政治经济学原理》的核心范畴？**

---

## 仓库目录导航（唯一事实源）

### 1. 演示主大纲与逐字讲稿（可直接排练与制图）

| 路径 | 用途 | 当前状态 |
| :--- | :--- | :--- |
| [`slides/outline_18p.md`](slides/outline_18p.md) | **唯一主大纲（18 页 / 29 分钟融合终稿，A 9:40 / B 9:05 / C 10:15）**，每篇 5 页工整精读 + 精炼一手财报与极简收束 | **主线终稿** |
| [`slides/script.md`](slides/script.md) | **18 页完整逐字讲稿**（1-to-1 对应 `outline_18p.md`，已按审阅意见压顺 P11/P17/P18 语速） | **主线终稿** |
| [`slides/ppt_design_plan.md`](slides/ppt_design_plan.md) · [`slides/direction-approved.md`](slides/direction-approved.md) | **18 页 PPT 视觉制作规格（审阅修订版）与方向 B 确认记录** | **已定稿出片** |
| [`slides/outline_16p.md`](slides/outline_16p.md) · [`outline_24p.md`](slides/outline_24p.md) · [`outline_20p.md`](slides/outline_20p.md) · [`outline_12p.md`](slides/outline_12p.md) | 历史迭代版本（已标注归档跳转） | 已归档 |

### 2. 文献精读、论证底稿与 Q&A 备查

| 路径 | 用途 | 当前状态 |
| :--- | :--- | :--- |
| [`docs/literature_notes/paper_cards.md`](docs/literature_notes/paper_cards.md) | **三篇核心英文论文单篇精读卡 + 《政治经济学原理》五大概念映射表** | 定稿就绪 |
| [`docs/literature_notes/comparison_matrix.md`](docs/literature_notes/comparison_matrix.md) | **三篇核心论文跨文本比较矩阵与互文节点**（直接支撑 P17） | 已更新对齐 |
| [`docs/literature_notes/reading_guide.md`](docs/literature_notes/reading_guide.md) | 课堂阅读导引（印刷/在线版页码对照与两条反例检验路径） | 已更新对齐 |
| [`docs/argument.md`](docs/argument.md) | 完整论证底稿（对齐全仓 `[1]–[25]` 统一编号） | 已同步 |
| [`docs/qa_prep.md`](docs/qa_prep.md) | **课后 Q&A 备答清单**（四大经典反驳 + 涉华/监管/宏观延伸追问备查） | 定稿就绪 |
| [`docs/literature_notes/supply_and_access.md`](docs/literature_notes/supply_and_access.md) | 供货与迁移一手研究札记（美光 FY25/FY26、英国 CMA 附录 I、四大云商现金流与微软跨财年复算、Amazon 折旧调整） | 一手核验完成 |
| [`docs/literature_notes/china_review.md`](docs/literature_notes/china_review.md) · [`docs/china_critical_analysis.md`](docs/china_critical_analysis.md) | 幕后涉华原文核查与制度背景备查（用于阅读甄别与 Q&A 备答，不占正片篇幅） | 备查归档 |
| [`docs/advisor_consultation.md`](docs/advisor_consultation.md) · [`docs/deep_research_report.md`](docs/deep_research_report.md) | 选题咨询反馈记录与早期多源深研归档（含五项勘误表） | 已更新 |

### 3. 统一证据台账与一手数据集

| 路径 | 用途 | 当前状态 |
| :--- | :--- | :--- |
| [`data/evidence_ledger.md`](data/evidence_ledger.md) | **全仓唯一证据台账**：主线一手核验 `[1]–[25]` + Q&A 延伸备查 `[Q1]–[Q5]` | **统一编号定稿** |
| [`data/hardware_prices.csv`](data/hardware_prices.csv) | 61 条 2025–2026 中国京东（经什么值得买收录）固定型号公开标价记录 | 已核验 |
| [`data/price_pairs.csv`](data/price_pairs.csv) | **5 组严格同款同规格详情页核验配对表**（支撑 P1 现实切口） | 一手复算完成 |
| [`data/infrastructure_cashflows.csv`](data/infrastructure_cashflows.csv) | **四大集团 2025/2026 自然年 1–9 月精确百万美元现金流原数**（支撑 P11） | SEC 一手复算完成 |
| [`data/hyperscalers_capex_2025_2026.csv`](data/hyperscalers_capex_2025_2026.csv) | 四大云商 9M 2026 购建付现、`\$1.016T` 未起租租约、云分部营业利润与美光对照（支撑 P11/P16） | SEC 一手复算完成 |
| [`data/README.md`](data/README.md) | 四份 CSV 字段定义、配对规则与会计口径红线 | 已更新 |
| [`literature/README.md`](literature/README.md) | 三篇核心期刊官方 DOI 与本地 PDF 存放约定（PDF 已 `.gitignore`） | 已就绪 |
| [`CONTRIBUTING.md`](CONTRIBUTING.md) · [`AGENTS.md`](AGENTS.md) | Git 协同规范与 AI 辅助五条学术红线约束 | 全体必读 |

---

## 三篇核心文献（汇报主体）

1. **van der Vlist, F., Helmond, A., & Ferrari, F. (2024).** *Big AI: Cloud infrastructure dependence and the industrialisation of artificial intelligence.* Big Data & Society, 11(1), 1–16. ([DOI](https://doi.org/10.1177/20539517241232630))
2. **Tan, J. S., & Thelen, K. (2026).** *Cloud Capitalism and the AI Transition.* Politics & Society, 54(2), 184–214. ([DOI](https://doi.org/10.1177/00323292251396395) ｜ [MIT Open Access](https://hdl.handle.net/1721.1/164969))
3. **Goodell Ugalde, E. (2026).** *Beyond techno-feudalism: A monopoly-capital analysis of artificial intelligence investment.* Capital & Class, OnlineFirst. ([DOI](https://doi.org/10.1177/03098168261448192))

---

## 当前里程碑进度

- [x] 完成三篇核心文献通读、单篇精读卡、跨文本比较矩阵与课堂阅读导引
- [x] 完成全量一手实证核验（四大云商 + 美光 + Amazon 折旧 SEC 报表、英国 CMA 附录 I、61 条京东价格记录与 5 组严格同款配对）
- [x] 融合两版优势，定稿 **18 页 / 29 分钟唯一主大纲（[`slides/outline_18p.md`](slides/outline_18p.md)）与完整逐字稿（[`slides/script.md`](slides/script.md)）**，并将涉华核查与延伸材料规整至 Q&A 备查层
- [x] 完成三方向视觉盲选与去模板化升级，定稿方向 B（青灰宣纸 `#F1F2EE` + 深松墨 + 矿物蓝 + 节制朱砂）并在本地 `slides/build/` 产出 **18 页 HTML 演示版 + 矢量 PDF + 可编辑 `.pptx`**（全量 18 页通过 `design_lint` 0 红灯，PPTX 丢字校验通过）
- [ ] **最后一步（课堂排练）**：三位同学按 [`slides/script.md`](slides/script.md) 配合演示文稿合练计时（A `9:40` / B `9:05` / C `10:15`）

---

## 隐私与版权声明

本仓库为 **Public 公开仓库**：所有论文 PDF（`literature/*.pdf`）、原始未脱敏归档（`archive/`）与二进制办公中间稿均已通过 `.gitignore` 排除；协同提交严禁写入成员实名、学号、私人邮箱或受版权保护附件。
