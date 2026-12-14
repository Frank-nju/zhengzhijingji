# 数据采录规范（`data/`）

本目录存放项目的一手观测数据与证据边界台账，核心文件为：
- [`evidence_ledger.md`](evidence_ledger.md)：所有外部证据的边界登记表。
- [`hardware_prices.csv`](hardware_prices.csv)：固定型号硬件终端零售价追踪表（已录入 61 条 2025–2026 公开可复核记录）。
- [`hyperscalers_capex_2025_2026.csv`](hyperscalers_capex_2025_2026.csv)：四大云巨头同期 SEC 一手财报对比表（筹建中）。

---

## `hardware_prices.csv` 填写与核验口径

### 选品结构
- **内存（主案例，`DRAM_PC`）**：主流 DDR5 6000 32GB (16GB×2) 套装（金百达银爵/白刃/黑刃、芝奇焰锋戟/焰锋戟X、海盗船复仇者与光威龙武-弈），严格区分与行业报告中的 `Consumer DRAM`（电视/网通/机顶盒等消费电子用）。
- **固态硬盘（主案例，`SSD_Client`）**：2TB PCIe 4.0 NVMe M.2 固定型号对照——**国产长江存储颗粒（致态 TiPlus7100 → 2025 年 11 月换代款 TiPlus7100s，严格分型号标注不混同）** vs **国际原厂无换代固定型号（三星 990 PRO 无散热片版，散热片版单列）**。
- **消费级显卡（辅助案例，`GPU_Consumer`）**：NVIDIA RTX 5070 12G（微星万图师/魔龙）与 RTX 5070 Ti 16G 辅助观察。

### 字段与核验分级说明

| 字段名 | 填写规范 | 示例 |
| :--- | :--- | :--- |
| `record_date` | 记录日期（ISO 格式 `YYYY-MM-DD`） | `2026-10-30` |
| `category` | 仅限 `DRAM_PC` / `SSD_Client` / `GPU_Consumer` | `SSD_Client` |
| `sku_model` | 完整品牌与固定型号（换代/散热片/联名版严格分列） | `致态 TiPlus7100s` |
| `capacity_spec` | 容量、通道、颗粒/时序与关键规格 | `2TB PCIe 4.0 NVMe M.2` |
| `region` | 市场地区 | `CN` |
| `platform` | 标注来源平台与核验路径：`JD_SelfOperated_via_SMZDM`（详情页明确标注京东自营）、`JD_via_SMZDM`（什么值得买京东筛选，含自营与第三方）、`JD_via_SMZDM_Search`（搜索卡片） | `JD_via_SMZDM` |
| `price_tier` | 仅限 `retail_listing`（活动标价/页面价）或 `retail_checkout`（用券/满减/PLUS 实付价），严禁混入合约价/现货价 | `retail_checkout` |
| `price_cny` | 纯数字人民币价格 | `1885` |
| `promo_or_stock_note` | 标注大促节点、优惠券条件、缺货或换代说明 | `详情页核验; 满10减2 + PLUS立减9.87; 134天新低` |
| `source_ref` | 永久可复核公开链接（`https://www.smzdm.com/p/<id>/`） | `https://www.smzdm.com/p/185098346/` |
| `recorder_handle` | 记录者 GitHub ID（不填真实姓名） | `Frank-nju` |
| `verified_by` | 核验等级：`smzdm_detail_verified`（已打开详情页逐项核验）或 `smzdm_search_card_pending`（仅搜索卡片核验，作图前建议人工点击链接二次复核） | `smzdm_detail_verified` |
