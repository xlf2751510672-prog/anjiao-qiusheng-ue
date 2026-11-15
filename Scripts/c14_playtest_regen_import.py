# Anjiao · 最小玩测入口批（第五十九批）· [玩测脚手架] 采集节点再生行播种（编辑器内执行，经 mcp_call.py）。
# 背景：DT_EcoCfg 的 REGEN-* 行组在第五十八批留空（⛔OPEN-0008 触发式断言）；
#   玩测采集链需要至少一个可采节点 ⇒ 本批为玩测节点行 CRE-SP-3（黑桦灵菌）补一行再生周期。
# 值来源：需/23-ecology §1.7「植物再生：采摘类 3-7 天再产」[初值] ⇒ 取下界 3 游戏日 [玩测脚手架][技术值]；
#   正式逐节点校准仍归 ⛔OPEN-0008 内容批（本行 SourceRef 标注玩测口径，不冒充正式校准）。
# 增量手法同 c13_eco_import：读既有行 → 合并新行（同 ID 覆盖）→ 整表写回。
# 枚举序数：Kind PERIOD=1。
# 用法：python -X utf8 Scripts/mcp_call.py Scripts/c14_playtest_regen_import.py
import unreal
import json

path = "/Game/Data/DT_EcoCfg"
DAY = 2880  # 1 游戏日模拟秒（INT-GAME-DAY 口径，同 c13_eco_import）

new_rows = [
    {"Name": "ECO-REGEN-PLAYTEST-BERRY", "Id": "ECO-REGEN-PLAYTEST-BERRY", "Kind": 1,
     "Subject": "REGEN", "Band": "", "Numer": 0, "Denum": 1, "Lower": 0, "Upper": 0,
     "Seconds": 3 * DAY, "Flag": False, "RefRowIds": ["CRE-SP-3"], "RoundingMode": 0,
     "SourceRef": "[玩测脚手架] 需/23-ecology §1.7 采摘类再生3-7天取下界3日 [初值][技术值]（正式校准 ⛔OPEN-0008）"},
]

if not unreal.EditorAssetLibrary.does_asset_exist(path):
    unreal.log_error("[C14] DT_EcoCfg not found — run c13_eco_import.py first.")
else:
    dt = unreal.EditorAssetLibrary.load_asset(path)
    existing_json = unreal.DataTableFunctionLibrary.export_data_table_to_json_string(dt)
    existing = json.loads(existing_json) if existing_json else []
    merged = {r["Name"]: r for r in existing if isinstance(r, dict) and "Name" in r}
    for r in new_rows:
        merged[r["Name"]] = r
    unreal.DataTableFunctionLibrary.fill_data_table_from_json_string(dt, json.dumps(list(merged.values()), ensure_ascii=False))
    unreal.EditorAssetLibrary.save_asset(path)
    unreal.log(f"[C14] DT_EcoCfg merged: {len(existing)} existing + {len(new_rows)} playtest regen = {len(merged)} rows.")