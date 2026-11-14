# Anjiao · C11 建表脚本（编辑器内执行，经 mcp_call.py）。
# 建 DT_EconCfg / DT_DunCfg 两张表载体（LFS）。
# DT_EconCfg：0 行（PRICE-* 定价行值 ⛔OPEN-0008 归内容导入批；🧊 冻结组零行）。
# DT_DunCfg：INS-* 保险定价已决行写实（OPEN-0203 ✅ 用户拍板 200/300+13%·8%/15%）+ DEATH-* 惩罚已决行（20%+10%）；
#            GEN-*/ROOM-*/EXIT-*/PRESS-* 生成规模 0 行 ⛔OPEN-0008。
# 用法：python -X utf8 Scripts/mcp_call.py Scripts/c11_create_table.py
# 手法同 C6~C10：DataTableFactory.struct 须 static_struct()；行填充经 fill_data_table_from_json_string。
import unreal
import json

asset_tools = unreal.AssetToolsHelpers.get_asset_tools()

# ---- DT_EconCfg（第十一张技术配置表，0 行）----
econ_path = "/Game/Data/DT_EconCfg"
if unreal.EditorAssetLibrary.does_asset_exist(econ_path):
    unreal.log("[C11] DT_EconCfg already exists — skip (idempotent).")
else:
    factory = unreal.DataTableFactory()
    factory.set_editor_property("struct", unreal.AnjiaoEconCfgRow.static_struct())
    dt = asset_tools.create_asset(asset_name="DT_EconCfg", package_path="/Game/Data",
                                  asset_class=unreal.DataTable, factory=factory)
    if dt is not None:
        unreal.EditorAssetLibrary.save_asset(econ_path)
        unreal.log("[C11] created DT_EconCfg (0 rows; PRICE-* 行值 ⛔OPEN-0008，🧊 冻结组零行).")
    else:
        unreal.log_error("[C11] failed to create DT_EconCfg.")

# ---- DT_DunCfg（第十二张技术配置表，INS-*/DEATH-* 已决行）----
dun_path = "/Game/Data/DT_DunCfg"
if unreal.EditorAssetLibrary.does_asset_exist(dun_path):
    unreal.log("[C11] DT_DunCfg already exists — skip create (idempotent).")
    dt = unreal.EditorAssetLibrary.load_asset(dun_path)
else:
    factory = unreal.DataTableFactory()
    factory.set_editor_property("struct", unreal.AnjiaoDunCfgRow.static_struct())
    dt = asset_tools.create_asset(asset_name="DT_DunCfg", package_path="/Game/Data",
                                  asset_class=unreal.DataTable, factory=factory)

if dt is not None:
    # INS-* 已决行（OPEN-0203 ✅，ADR-0030 D-9；↑ 需/26-dungeon §6）+ DEATH-* 已决行（↑ 需/11-world §6.2.3）。
    # 行值 = 需求层已决初值（非 ⛔ 猜测）；SourceRef 指向需求层小节。
    # kind 枚举值：BAND_EDGE=0 PERIOD=1 RATE=2 MULT=3 FLAG=4 CAP=5（EAnjiaoCfgKind 序数）。
    def row(rid, kind, subj, band, numer, denum, lower, upper, seconds, srcref):
        return {"Id": rid, "Kind": kind, "Subject": subj, "Band": band,
                "Numer": numer, "Denum": denum, "Lower": lower, "Upper": upper,
                "Seconds": seconds, "Flag": False, "RefRowIds": [],
                "RoundingMode": 0, "SourceRef": srcref}

    decided_rows = [
        # 生命险（强制）：固定 200/涨价 300 + 比例 13% + 涨价窗口 2 游戏日。
        row("DUN-INS-LIFE-FIXED", 5, "INS-LIFE", "FIXED", 200, 1, 0, 0, 0, "需/26-dungeon §6.2 常态固定200"),
        row("DUN-INS-LIFE-SURCHARGE", 5, "INS-LIFE", "SURCHARGE", 300, 1, 0, 0, 0, "需/26-dungeon §6.2 死亡涨价300"),
        row("DUN-INS-LIFE-RATIO", 3, "INS-LIFE", "RATIO", 130, 1000, 0, 0, 0, "需/26-dungeon §6.2 比例13%"),
        row("DUN-INS-LIFE-WINDOW", 1, "INS-LIFE", "WINDOW", 2, 1, 0, 0, 2, "需/26-dungeon §6.2 涨价窗口2游戏日"),
        # 装备险（可选最多 2 件）：1 件 8% / 2 件 15% + 件数上限 2。
        row("DUN-INS-EQUIP-RATIO-1", 3, "INS-EQUIP", "RATIO-1", 80, 1000, 0, 0, 0, "需/26-dungeon §6.3 1件8%"),
        row("DUN-INS-EQUIP-RATIO-2", 3, "INS-EQUIP", "RATIO-2", 150, 1000, 0, 0, 0, "需/26-dungeon §6.3 2件15%"),
        row("DUN-INS-EQUIP-COUNT-CAP", 5, "INS-EQUIP", "COUNT-CAP", 2, 1, 0, 0, 0, "需/26-dungeon §6.3 件数上限2"),
        # 简单模式原地继续惩罚：基础 20% + 递增 10%（已决规则参数）。
        row("DUN-DEATH-PENALTY-BASE", 3, "DEATH", "PENALTY-BASE", 200, 1000, 0, 0, 0, "需/11-world §6.2.3 基础20%"),
        row("DUN-DEATH-PENALTY-STEP", 3, "DEATH", "PENALTY-STEP", 100, 1000, 0, 0, 0, "需/11-world §6.2.3 递增10%"),
    ]
    json_rows = []
    for r in decided_rows:
        entry = {"Name": r["Id"]}
        entry.update(r)
        json_rows.append(entry)
    json_str = json.dumps(json_rows, ensure_ascii=False)
    unreal.DataTableFunctionLibrary.fill_data_table_from_json_string(dt, json_str)
    unreal.EditorAssetLibrary.save_asset(dun_path)
    unreal.log(f"[C11] DT_DunCfg filled {len(decided_rows)} INS/DEATH decided rows (GEN/ROOM/EXIT/PRESS 0 rows ⛔OPEN-0008).")
else:
    unreal.log_error("[C11] failed to create DT_DunCfg.")