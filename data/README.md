# 数据目录说明（`data/`）

本目录存放全仓统一口径的一手观测数据、财务复算表与证据边界台账：

| 文件 | 用途与口径 |
| :--- | :--- |
| [`evidence_ledger.md`](evidence_ledger.md) | **全仓唯一统一编号证据台账**：主屏一手核验 `[1]–[25]` + 课堂 Q&A 拓展 `[Q1]–[Q5]` |
| [`hardware_prices.csv`](hardware_prices.csv) | 61 条 2025–2026 中国京东公开历史爆料记录（40 条 `smzdm_detail_verified` + 21 条 `smzdm_search_card_pending`） |
| [`price_pairs.csv`](price_pairs.csv) | **严口径同款标价复算表**：仅保留 `smzdm_detail_verified` + `retail_listing` + 型号/规格/平台完全一致的 5 组序列（含原 CSV 行号） |
| [`infrastructure_cashflows.csv`](infrastructure_cashflows.csv) | **四大集团现金流精确原数表（百万美元）**：Alphabet / Amazon / Microsoft / Meta 2025 与 2026 自然年 1–9 月经营现金流、物业设备购建付现及比值 |
| [`hyperscalers_capex_2025_2026.csv`](hyperscalers_capex_2025_2026.csv) | 四大云巨头 2026 Q3 未来未起租表外租约、分部营业利润与上游美光 FY2026 财报全景对照（十亿美元，先算后舍入） |

---

## 零售价格表采录与使用防线

1. **严禁跨代/跨时序直连算涨幅**：`芝奇 焰锋戟 C30`（2025）与 `焰锋戟X C36`（2026）、`致态 TiPlus7100`（2025）与 `TiPlus7100s`（2026）不得拼成单款连续涨幅；主屏展示请严格以 [`price_pairs.csv`](price_pairs.csv) 的 5 组同款标价为准（如 P1 开场使用 `致态 TiPlus7100s` 第 36、38、41 行三个离散点：2159 → 1899 → 1959 元，不补画中间月份）。
2. **严分标价与券后价、已核与待核**：21 条 `smzdm_search_card_pending` 记录（含三星 990 PRO 2026 下半年多点与显卡 7 条记录）在未逐一打开详情页核对自营/第三方与库存状态前，不作为主屏强因果依据。
3. **财务口径红线**：`ocf_minus_capex_2026_usd_b` 为“经营活动现金净流入减购建物业及设备付现”的简单差额，不等同于各公司自定口径自由现金流；未起租表外租约跨多年且部分附生效条件，不与当期付现相加。
