# 数据采录规范（`data/`）

本目录存放项目的一手观测数据与证据边界台账，核心文件为：
- [`evidence_ledger.md`](evidence_ledger.md)：所有外部证据的边界登记表。
- [`hardware_prices.csv`](hardware_prices.csv)：固定型号硬件终端零售价追踪表。

---

## `hardware_prices.csv` 填写口径

在补齐真实、可复核的多日期零售价格记录前，汇报开场统一表述为**“价格变化与分化”**，严禁填写估算值或未经核实的涨幅。

### 选品要求
- **内存（主案例）**：选 1–2 个固定主流型号（例如同一品牌的特定 DDR5 套条或 DDR4 单条），明确区分其与报告中的 `Consumer DRAM`（电视/网通等消费电子用）。
- **固态硬盘 SSD（主案例）**：选 1–2 个固定主流型号（例如特定 PCIe 4.0 1TB/2TB 型号）。
- **消费级显卡（辅助案例）**：最多选 1 个固定主流型号作为辅助观察。

### 字段说明

| 字段名 | 填写规范 | 示例 |
| :--- | :--- | :--- |
| `record_date` | 记录日期（ISO 格式 `YYYY-MM-DD`） | `2026-11-05` |
| `category` | 仅限 `DRAM_PC` / `SSD_Client` / `GPU_Consumer` | `DRAM_PC` |
| `sku_model` | 完整品牌与固定型号（不可中途换代） | `BrandX-ModelY-DDR5-6000` |
| `capacity_spec` | 容量、通道与关键规格 | `32GB (16GBx2) CL30` |
| `region` | 市场地区 | `CN` |
| `platform` | 统一电商平台与店铺类型（如官方自营） | `JD_SelfOperated` |
| `price_tier` | 价格层级：本表仅记 `retail_listing`（标价）或 `retail_checkout`（券后到手价），严禁混入合约价/现货价 | `retail_checkout` |
| `price_cny` | 纯数字人民币价格 | `699` |
| `promo_or_stock_note` | 标注大促（如双 11）、领券、无货或换代情况 | `双11满减券后; 有货` |
| `source_ref` | 公开商品页链接或本地截图编号（截图不上传公开库，可放微信群/网盘互核） | `screenshot_20261105_01` |
| `recorder_handle` | 记录者 GitHub ID（不填真实姓名） | `Frank-nju` |
| `verified_by` | 复核队友 GitHub ID（PR 审核时填写） | `teammate-handle` |
