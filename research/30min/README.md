# 从硬件价格看 AI 基础设施扩张的政治经济学

> 《政治经济学原理》课程期中汇报协同仓库（资本积累 · 产能配置 · 收益分配）

> **独立研究存档**　此稿从共同底稿 ff618bd 发展而来，保留了当时的证据编号与价格空表链接。主分支 #3 已补入 61 行记录。请从[两版对读与核算](../README.md)进入合用方案，价格以[主目录数据表](../../data/hardware_prices.csv)为准。

**本版课堂汇报**　[30 分钟讲稿](slides/script.md) · [24 页大纲](slides/outline_24p.md) · [涉华论述核查](docs/literature_notes/china_review.md)。[早期短稿](slides/script_12p.md)仅供对照。

## 项目简介

本项目以近期**内存（DRAM）与固态硬盘（SSD）**价格的变化与分化为主要现实切口（消费级显卡作辅助案例），围绕**三篇英文期刊论文的比较阅读**展开，探讨以下共同问题：

> **AI 基础设施扩张如何改变硬件供给配置和使用者的接入条件？**

论证链条涵盖五个递进环节：`收益预期 → 资本开支与设备需求 → 产能与产品组合重配 → 分层级价格传导 → 基础设施控制权与利益分配`。

---

## 仓库目录导航

| 路径 | 用途 | 协同方式 |
| :--- | :--- | :--- |
| [`docs/argument.md`](docs/argument.md) | 选题论证稿及展示版入口 | 保留初稿供对照 |
| [`docs/advisor_consultation.md`](docs/advisor_consultation.md) | 选题咨询与教师反馈（小组转述） | 排练安排 |
| [`docs/literature_notes/comparison_matrix.md`](docs/literature_notes/comparison_matrix.md) | 三篇核心论文的跨文本比较矩阵与互文整理 | 分篇精读补充 |
| [`docs/qa_prep.md`](docs/qa_prep.md) | 四个必答反驳与课堂 Q&A 备答清单 | 持续完善 |
| [`data/evidence_ledger.md`](data/evidence_ledger.md) | 证据台账（严格登记“能支持什么 / 不能支持什么”） | 新增证据必登记 |
| [`data/hardware_prices.csv`](https://github.com/Frank-nju/zhengzhijingji/blob/ff618bdf5184cd065b15b18ec6ab63d441b1b4ff/data/hardware_prices.csv) | 固定型号硬件多日期终端零售价追踪表（见 [`data/README.md`](https://github.com/Frank-nju/zhengzhijingji/blob/ff618bdf5184cd065b15b18ec6ab63d441b1b4ff/data/README.md)） | 按口径录入并互核 |
| [涉华原文核查](docs/literature_notes/china_review.md) | 三篇论文的中国论述、证据与适用范围 | 发言前核对 |
| [24 页大纲](slides/outline_24p.md) | 30 分钟主讲与 27 分钟、加时方案 | 制图和排练 |
| [三人讲稿](slides/script.md) | 每人约 10 分钟，问答另计 | 主讲版本 |
| [`literature/README.md`](../../literature/README.md) | 三篇核心期刊论文官方 DOI 与本地存放约定（PDF 已 `.gitignore`） | 本地自行下载放入 |
| [`CONTRIBUTING.md`](../../CONTRIBUTING.md) | **3 分钟上手的 Git 协同规范**（含非技术队友指南） | 全体成员遵守 |
| [`AGENTS.md`](../../AGENTS.md) | AI 辅助写作与分析的统一证据边界规则 | 接入 AI 工具时必读 |

---

## 三篇核心文献

1. **van der Vlist, F., Helmond, A., & Ferrari, F. (2024).** *Big AI: Cloud infrastructure dependence and the industrialisation of artificial intelligence.* Big Data & Society, 11(1), 1–16. ([DOI](https://doi.org/10.1177/20539517241232630))
2. **Tan, J. S., & Thelen, K. (2026).** *Cloud Capitalism and the AI Transition.* Politics & Society, 54(2), 184–214. ([DOI](https://doi.org/10.1177/00323292251396395) ｜ [MIT Open Access](https://hdl.handle.net/1721.1/164969))
3. **Goodell Ugalde, E. (2026).** *Beyond techno-feudalism: A monopoly-capital analysis of artificial intelligence investment.* Capital & Class, OnlineFirst. ([DOI](https://doi.org/10.1177/03098168261448192))

> 完整口径说明与本地存放指引见 [`literature/README.md`](../../literature/README.md)。

---

## 当前里程碑与待办

- [x] 完成选题论证初稿与三篇核心文献通读
- [x] 建立脱敏后的 GitHub 协同仓库与文档/数据脚手架
- [x] 按反馈保留三篇论文，逐项核查涉华论述及中国案例
- [ ] 补齐 [`data/hardware_prices.csv`](https://github.com/Frank-nju/zhengzhijingji/blob/ff618bdf5184cd065b15b18ec6ab63d441b1b4ff/data/hardware_prices.csv) 内存/SSD 固定型号多日期零售价记录
- [x] 对照三份论文全文、注释和跨文本引用
- [ ] 根据 [24 页大纲](slides/outline_24p.md) 制作演示文稿并按[讲稿](slides/script.md)计时排练

---

## 隐私与版权声明

本仓库为 **Public 公开仓库**：
- 所有论文原文 PDF（`literature/*.pdf`）、原始 `.docx` 初稿及含个人实名的通讯记录（`archive/`）均已通过 `.gitignore` 排除，仅保留在成员本地。
- 协同提交时请勿在文档、数据表或 Commit 信息中写入个人实名、学号、手机号、个人邮箱或未授权的付费报告正文表格。
