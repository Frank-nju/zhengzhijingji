# 从硬件价格看 AI 基础设施扩张的政治经济学

> 《政治经济学原理》课程期中汇报协同仓库（资本积累 · 产能配置 · 收益分配）

## 项目简介

本项目以近期**内存（DRAM）与固态硬盘（SSD）**价格的变化与分化为主要现实切口（消费级显卡作辅助案例），围绕**三篇英文期刊论文的比较阅读**展开，探讨以下共同问题：

> **AI 基础设施扩张如何改变硬件供给配置和使用者的接入条件？**

论证链条涵盖五个递进环节：`收益预期 → 资本开支与设备需求 → 产能与产品组合重配 → 分层级价格传导 → 基础设施控制权与利益分配`。

---

## 仓库目录导航

| 路径 | 用途 | 协同方式 |
| :--- | :--- | :--- |
| [`docs/argument.md`](docs/argument.md) | **核心论证主稿**（由原论证稿脱敏转换，唯一事实源） | PR 协同修订 |
| [`docs/advisor_consultation.md`](docs/advisor_consultation.md) | 选题咨询问题与导师反馈追踪 | 收到回复后更新 |
| [`docs/literature_notes/comparison_matrix.md`](docs/literature_notes/comparison_matrix.md) | 三篇核心论文的跨文本比较矩阵与互文整理 | 分篇精读补充 |
| [`docs/qa_prep.md`](docs/qa_prep.md) | 四个必答反驳与课堂 Q&A 备答清单 | 持续完善 |
| [`data/evidence_ledger.md`](data/evidence_ledger.md) | 证据台账（严格登记“能支持什么 / 不能支持什么”） | 新增证据必登记 |
| [`data/hardware_prices.csv`](data/hardware_prices.csv) | 固定型号硬件多日期终端零售价追踪表（见 [`data/README.md`](data/README.md)） | 按口径录入并互核 |
| [`slides/outline_12p.md`](slides/outline_12p.md) | 12 页 PPT 论证顺序、图表规划与分工看板 | 定稿前同步修订 |
| [`slides/script.md`](slides/script.md) | 12–15 分钟汇报逐页讲稿 | 按板块认领撰写 |
| [`literature/README.md`](literature/README.md) | 三篇核心期刊论文官方 DOI 与本地存放约定（PDF 已 `.gitignore`） | 本地自行下载放入 |
| [`CONTRIBUTING.md`](CONTRIBUTING.md) | **3 分钟上手的 Git 协同规范**（含非技术队友指南） | 全体成员遵守 |
| [`AGENTS.md`](AGENTS.md) | AI 辅助写作与分析的统一证据边界规则 | 接入 AI 工具时必读 |

---

## 三篇核心文献

1. **van der Vlist, F., Helmond, A., & Ferrari, F. (2024).** *Big AI: Cloud infrastructure dependence and the industrialisation of artificial intelligence.* Big Data & Society, 11(1), 1–16. ([DOI](https://doi.org/10.1177/20539517241232630))
2. **Tan, J. S., & Thelen, K. (2026).** *Cloud Capitalism and the AI Transition.* Politics & Society, 54(2), 184–214. ([DOI](https://doi.org/10.1177/00323292251396395) ｜ [MIT Open Access](https://hdl.handle.net/1721.1/164969))
3. **Goodell Ugalde, E. (2026).** *Beyond techno-feudalism: A monopoly-capital analysis of artificial intelligence investment.* Capital & Class, OnlineFirst. ([DOI](https://doi.org/10.1177/03098168261448192))

> 完整口径说明与本地存放指引见 [`literature/README.md`](literature/README.md)。

---

## 当前里程碑与待办

- [x] 完成选题论证初稿与三篇核心文献通读
- [x] 建立脱敏后的 GitHub 协同仓库与文档/数据脚手架
- [ ] 根据导师对选题范围与文献组合的反馈修订 [`docs/advisor_consultation.md`](docs/advisor_consultation.md) 与 [`docs/argument.md`](docs/argument.md)
- [ ] 补齐 [`data/hardware_prices.csv`](data/hardware_prices.csv) 内存/SSD 固定型号多日期零售价记录
- [ ] 深化三篇文献精读笔记与跨文本对照（[`docs/literature_notes/`](docs/literature_notes/)）
- [ ] 完成 12 页 PPT（[`slides/outline_12p.md`](slides/outline_12p.md)）与 12–15 分钟讲稿（[`slides/script.md`](slides/script.md)）并排练计时

---

## 隐私与版权声明

本仓库为 **Public 公开仓库**：
- 所有论文原文 PDF（`literature/*.pdf`）、原始 `.docx` 初稿及含个人实名的通讯记录（`archive/`）均已通过 `.gitignore` 排除，仅保留在成员本地。
- 协同提交时请勿在文档、数据表或 Commit 信息中写入个人实名、学号、手机号、个人邮箱或未授权的付费报告正文表格。
