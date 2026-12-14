# 证据台账与边界约束（Evidence Ledger）

> 本文档用于集中登记项目使用的每一类外部证据，严格区分**“当前能支持什么”**与**“仍不能支持什么”**。任何新增财报、行业报告或价格数据写入正文/PPT 前，须先在此登记。

---

## 一、已有证据边界表

| 编号 | 证据来源与日期 | 证据层级 | 当前能支持什么 | 仍不能支持什么 | 核验状态 |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `[1]` | van der Vlist, Helmond & Ferrari (2024), *Big Data & Society* | 学术论文（Technography） | 刻画 AWS/Azure/GCP 全栈云 AI 生态依赖、双重守门人角色及与 NVIDIA 的上游互依 | 对 2026 年消费级硬件零售涨价的直接因果识别；不能当作 2026 年完整云产品清单（目录采于 2023 年） | 已精读 |
| `[2]` | Tan & Thelen (2026), *Politics & Society* | 学术论文（历史与组织比较） | 解释云商业模式由轻资产转重资产、半垂直整合、面向大企业、政商技术民族主义联盟及行业内分配分化 | 对单一硬件产品价格波动的因果计量估计 | 已精读 |
| `[3]` | Goodell Ugalde (2026), *Capital & Class* | 学术论文（马政经理论论证） | 提供过度积累、三大剩余吸收机制、资本有机构成与精神磨损的理论分析框架 | 将“AI 投资过剩/泡沫必然破裂”直接当作已证实的经验事实（需独立指标检验） | 已精读 |
| `[4]` | [Alphabet Inc. 2026 Q3 Form 10-Q](https://www.sec.gov/Archives/edgar/data/1652044/000165204426000084/goog-20260930.htm)（截至 2026-09-30） | 一手上市公司财报 | 集团前九个月资本开支由 636 亿美元升至 1320 亿美元（取整），另报 Google Cloud 分部营业利润 | 将全部 CapEx 等同于 AI 芯片采购额，或据此推论某款内存涨价由其造成 | 已核原文第 9、42、55 页，详见表后说明 |
| `[5]` | [TrendForce 新闻稿](https://www.trendforce.com/presscenter/news/20260930-13258.html)（2026-09-30） | 行业机构预测口径 | 服务器优先配置、显存供给受限线索，及 4Q26 传统 DRAM 合约价环比 +10%–15%、NAND Flash 合约价 +15%–20% 的**预测** | 预测已经实现，或中国零售端所有内存/SSD 型号同步上涨 | 已核公开页面 |
| `[6]` | [TrendForce Specialty DRAM 公开摘要](https://www.trendforce.com/research/download/RP261030HH)（2026-10-30） | 行业机构公开摘要 | Consumer DRAM 现货价从高点回落、与合约价出现分化。电视、网通和 SSD 的用途举例见 [5] | PC 零售内存条、所有 DDR5 套条或 SSD 均已全面回落（未使用付费正文） | 已核公开页面 |
| `[7]` | [英国 CMA 2026 年竞争执法并行管辖年度报告](https://www.gov.uk/government/publications/annual-report-on-concurrency-2026/annual-report-on-concurrency-for-2026)（2026-06-02） | 政府反垄断监管文件 | 英国公共云基础设施市场的显著市场权力及迁移、互操作与软件许可障碍 | 全球云市场份额结论，或中国显卡/内存零售市场的违法/合谋认定 | 已核 [Cloud services](https://www.gov.uk/government/publications/annual-report-on-concurrency-2026/annual-report-on-concurrency-for-2026#cloud-services) 第 1–5 段，区分 2025 调查和 2026 跟进 |
| `[8]` | [`hardware_prices.csv`](https://github.com/Frank-nju/zhengzhijingji/blob/ff618bdf5184cd065b15b18ec6ab63d441b1b4ff/data/hardware_prices.csv)（待补齐） | 一手零售价格观测记录 | 同型号、同平台、多日期的终端零售价变化与分化轨迹（含反证检验） | 脱离供给/库存/促销背景的单因素 AI 因果归因 | **待采录** |
| `[9]` | [Micron FY2026 Form 10-K](https://www.sec.gov/Archives/edgar/data/723125/000072312526000023/mu-20260903.htm)（财年截至 2026-09-03） | 全球公司年报，管理层解释与财务附注 | 第 10 页界定 MCBU 与渠道，第 55–57 页区分 DRAM 供给转向、部门出货与售价，第 59、88 页说明保证金、履约义务 | 未披露转供对应的中国零售型号、具体去向和数量。多年采购承诺不等于已实现收入 | 已核原文，FY2026 为 53 周，前两财年各 52 周 |
| `[10]` | [Micron 退出 Crucial 消费业务公告](https://investors.micron.com/news/press-release/2025/Micron-Announces-Exit-from-Crucial-Consumer-Business-12-03-2025/default.aspx)（2025-12-03） | 全球渠道公告，企业自述 | 前三段说明退出范围、计划供货至 2026 年 2 月底及优先支持战略客户的动机 | 无法确定门店售罄日、行业净供货变化或退出的唯一原因。与 [9] 同源 | 已核公告 |
| `[11]` | [Amazon 2026 Q3 Form 10-Q](https://www.sec.gov/Archives/edgar/data/1018724/000101872426000040/amzn-20260930.htm)（截至 2026-09-30） | 全球公司季报 | 第 3、28 页对照集团现金流与现金资本开支，第 25–26、33 页对照 AWS 资产净增加额及营业利润 | AWS 资产净增加含非现金项目，集团购建支出还涉及履约网络。不能拆出 AI 专属投资回报 | 已核原文 |
| `[12]` | 英国 CMA [云基础设施调查终报](https://assets.publishing.service.gov.uk/media/688b8891fdde2b8f73469544/final_decision_report.pdf)及[附录 I](https://assets.publishing.service.gov.uk/media/688b80af5612925da6a94da9/Appendix_I_-_Prevalence_of_multi-cloud.pdf)（报告署期 2025-07-31） | 英国公共云市场调查及客户支出匹配 | 摘要第 23–28 段、正文第 3.479–3.489 段、附录 I.5–I.25。区分多云客户占比、支出权重、主云份额和迁移障碍 | 三家客户数据有匹配误差和支出门槛。无法识别同一工作负载能否迁移，不能外推到全球或单独推断 AI 用户的情况 | 已核原文及表 I.2、I.3 |
| `[13]` | Carollo 等（2026 年 11 月），[FEDS 2026-074](https://www.federalreserve.gov/econres/feds/files/2026074pap.pdf)，正文第 12 页第 5 节 | 美国研究人员工作论文，综述与引述 | 美国若干硬件价格上行，总体 PCE 影响有限。第 90 百分位与中位暴露类别的通胀差系转引 Leonard 等 | 不能当作美联储理事会正式结论、作者自做的因果估计或中国零售涨幅。不能替代三篇期刊论文 | 已核第 12 页及参考文献，未独立核到被引估计原稿 |
| `[14]` | Microsoft [截至 2026-06 的 10-K](https://www.sec.gov/Archives/edgar/data/789019/000119312526323660/msft-20260630.htm)第 53 页、[截至 2025-12 的 10-Q](https://www.sec.gov/Archives/edgar/data/789019/000119312526027207/msft-20251231.htm)第 6 页、[截至 2026-09 的 10-Q](https://www.sec.gov/Archives/edgar/data/789019/000119312526436133/msft-20260930.htm)第 6 页 | 全球集团现金流量表 | 用财年、半年和单季数据还原 2025 与 2026 自然年前九个月 | 9 月季报只覆盖三个月。购建付现不能代替 Azure 采购额 | 已核两期比较列，并与 [SEC XBRL](https://data.sec.gov/api/xbrl/companyfacts/CIK0000789019.json) 对照 |
| `[15]` | [Meta 2026 Q3 Form 10-Q](https://www.sec.gov/Archives/edgar/data/1326801/000162828026066773/meta-20260930.htm)第 10、21 页 | 全球集团季报 | 经营现金流与设备等购建付现。不可取消承诺还涉及第三方云、能源、消费硬件 | 不能把 Meta 当作与 AWS 同类的公共云分部。未把承诺额计入当期付现 | 已核，比较列为 2026 在前、2025 在后 |
| `[16]` | [Amazon 2025 Form 10-K](https://www.sec.gov/Archives/edgar/data/1018724/000101872426000004/amzn-20251231.htm)第 41、47 页 | 全球集团会计估计变更 | 2024 年服务器估计寿命延长，2025 年部分服务器及网络设备由六年改为五年，当年折旧摊销费用因此增加 14 亿美元 | 不代表所有 GPU 五年报废，不能直接度量精神磨损或过度积累 | 已核 Note 1 及设备年限表注 |
| `[17]` | 马克思《资本论》第一卷英译本 [Machinery and Modern Industry §3B](https://www.marxists.org/archive/marx/works/1867-c1/ch15.htm#S3b)、[The General Law of Capitalist Accumulation §2](https://www.marxists.org/archive/marx/works/1867-c1/ch25.htm#S2)，第三卷 [Ch. 13](https://www.marxists.org/archive/marx/works/1894-c3/ch13.htm) | 课程概念原典，以英文版节标题定位 | 设备尚能运转时的价值损失，积累与既有资本集中，利润量和利润率的区分 | 不能从经典文本推出当代设备寿命，企业财报营业利润率也不能直接替代理论利润率 | 已核相应段落，中文版章次可能不同 |
| `[18]` | [阿里巴巴 2026 财年 20-F](https://www.sec.gov/Archives/edgar/data/1577552/000119312526231755/baba-20260331.htm)（截至 2026-03-31）第 125、140 页 | 企业年报，云智能集团，跨地区 | 公共云业务含计算、数据库与百炼。分部收入增长 34%，剔除集团并表子公司后增长 33% | 分部含非 AI 及境外业务，外部收入不能拆成中国 AI 设备投资回报 | 已核公共云说明和分部分析 |
| `[19]` | [阿里云百炼 OpenAI Chat 接口兼容](https://help.aliyun.com/zh/model-studio/compatibility-of-openai-with-dashscope)、[DeepSeek 首次调用 API](https://api-docs.deepseek.com/zh-cn/)（2026-12-14 核读） | 中国厂商技术文档，百炼以北京地域为例 | 支持的基础聊天调用可沿用兼容格式。百炼列出密钥、服务地址、模型名及地域要求 | 未实测模型输出等价、数据库迁移或端到端切换成本。页面随版本变化 | 已核两家文档 |
| `[20]` | [DeepSeek-V3 Technical Report](https://arxiv.org/pdf/2412.19437)，arXiv:2412.19437v2，2025-02-18，第 5 页表 1 及下方说明 | 团队技术报告，单一模型正式训练，无地域市场价格 | 2,788,000 H800 GPU 小时，假定 2 美元/卡时，合计 557.6 万美元 | 不含前期研究、消融试验及上线后的推理。不是 R1 的数据，未检验总体需求反弹 | 已核表注和计算 |
| `[21]` | 微软亚洲研究院 [北京研讨会议程](https://www.microsoft.com/en-us/research/event/2025-msra-startrack-seminars-july-edition/)（2025-07-15）、[与清华研究者合作的项目介绍](https://www.microsoft.com/en-us/research/articles/star-polyamath/?lang=zh-cn)（2026-11-26） | 机构公开记录，北京活动安排及跨机构研究 | [2] 注 72 的概括须区分特定实验室、服务对象和其他在华联系。后项为论文在线发表后的补充 | 议程不能确认出席情况，合作不能定位全部研究人员。无法证明关闭事件不存在或总体规模不变 | 已核日期、地点、合作对象 |
| `[22]` | Dan Wang，[2020 Letter](https://danwang.co/2020-letter/)（2021-01-01），检索 “aligned the interests” | [2] 注 74 原引评论 | 解释早期供应限制可能使企业与国家技术自主诉求更加一致 | 不估计此后对云商支持的增量，不能当作后续政策评估 | 已回查注 74 及评论 |
| `[23]` | 国务院 [新一代人工智能发展规划](https://www.gov.cn/zhengce/content/2017-07/20/content_5211996.htm)，国发〔2017〕35 号，2017-07-08 | 中国政策，第三部分及专栏 4 | 已提出开源软硬件平台与智能化基础设施建设 | 先有政策目标不排除后来外部压力强化目标，规划不等于实际投入 | 已核原文 |
| `[24]` | [全国一体化算力网实施意见](https://www.ndrc.gov.cn/xxgk/zcfb/tz/202312/t20231229_1363000.html)，发改数据〔2023〕1779 号，第（四）至（六）、（十八）项；[国务院关于深入实施“人工智能+”行动的意见](https://www.gov.cn/zhengce/content/202508/content_7037861.htm)，国发〔2025〕11 号，第（九）项 | 中国政策，2023-12-25、2025-08-21 成文 | 跨区任务与时延、供需匹配、中小企业接入和按需付费等多重目标 | 政策目标不能证明利用率、普惠成效或特定出口限制的净影响 | 已核条款 |
| `[25]` | [万国数据 2025 年 20-F](https://www.sec.gov/Archives/edgar/data/1526125/000110465926051006/gds-20251231x20f.htm)，截至 2025-12-31，第 26–27、92、95–96、146 页 | 公司在中国的数据中心组合，面积与财务披露 | 承诺面积与计费面积不同，进场有时滞。部分承诺含非约束性材料。公司披露剔除相关不再并表收益后仍有亏损 | 计费面积不能代表 GPU 忙碌程度或全国智算中心利用率。净利润不能直接衡量单个项目回报 | 已核指标定义、原数和表注 1，见[中国案例](../docs/literature_notes/china_review.md) |

### 展示稿采用的补充定位

- [4] 第 30、58 页记载 2026-03-11 完成 Wiz 收购，第 38 页记载当期没有 A/C 股回购且授权余额尚存，第 57–58 页区分未来现金承诺和或有义务。并购与设备购建在现金流量表中分列。
- [12] 第 266–267 页第 6.53–6.58 段有用户感受和成功切换的反例。第 283 页第 6.130(b) 段是客户从 AWS 转往 GCP 的内部成本估算，未给实际结算金额。
- 供长版第 10 页、短版第 5 页使用的[四家集团同期数据](infrastructure_cashflows.csv)按全球合并口径取经营活动现金流量净额及物业设备购建付现，单位百万美元。计算细节和未采纳的说法见[写作依据](../docs/report_readiness.md)。

### 本轮复核说明（2026-12-14）

- 以小组提供的三份 PDF 为本次核对版本。[1] 乌得勒支大学存档、[2] MIT 在线版各含一页机构封面。[3] 全文 26 页，无额外封面，已核第 6 页互引、第 12–17 页三种机制、第 19 页精神磨损、第 20–22 页危机判断及第 23 页参考文献。见[逐篇涉华核查](../docs/literature_notes/china_review.md)。
- [4] 和 [11] 取现金流量表九个月列的经营现金流和购建物业及设备的现金流出绝对值。Amazon 管理层另列扣除资产出售回款及激励后的现金资本开支，勿与总额混算。[4] 第 42 页还列出未分摊至分部的部分 AI 共同研发成本。
- [5] 的 PC DRAM 段提到当年约定量履行情况，对下一年供给下降使用可能语气。客户端 SSD 段提及库存缓冲。两者均需与企业级产品区分。

具体计算、反例和检验方法见[供货承诺与云迁移研究札记](../docs/literature_notes/supply_and_access.md)。

---

## 二、待补充核查事项

- [ ] 补齐 `hardware_prices.csv`（内存 1–2 个固定型号、SSD 1–2 个固定型号、显卡 1 个辅助型号，至少 3–4 个可复核日期节点）。
- [x] 用 [11] Amazon 同期财报核对现金购建支出口径，避免单一公司推论。
- [x] 核对 `[4]` 与 `[7]` 的精确节号/页码并填入备注。

文献 [1]–[3] 的原文定位与反证问题见[课堂阅读导引](../docs/literature_notes/reading_guide.md)。
