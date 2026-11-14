# Anjiao · C10 建表脚本（编辑器内执行，经 mcp_call.py）。
# 建 DT_EcoCfg / DT_MgcCfg 两张表载体（LFS）。
# DT_EcoCfg：THERMAL-* 已决行按 ADR-0028 第 9 条填值（OPEN-0229 已决）；其余行组 0 行 ⛔OPEN-0008。
# DT_MgcCfg：0 行 ⛔OPEN-0008/0021（行值归内容导入批次）。
# 用法：python -X utf8 Scripts/mcp_call.py Scripts/c10_create_table.py
# 手法同 C6~C9：DataTableFactory.struct 须 static_struct()；行填充经 fill_data_table_from_json_string。
import unreal
import json

asset_tools = unreal.AssetToolsHelpers.get_asset_tools()

# ---- DT_EcoCfg（第十六张技术配置表）----
eco_path = "/Game/Data/DT_EcoCfg"
if unreal.EditorAssetLibrary.does_asset_exist(eco_path):
    unreal.log("[C10] DT_EcoCfg already exists — skip create (idempotent).")
    dt = unreal.EditorAssetLibrary.load_asset(eco_path)
else:
    factory = unreal.DataTableFactory()
    factory.set_editor_property("struct", unreal.AnjiaoEcoCfgRow.static_struct())
    dt = asset_tools.create_asset(asset_name="DT_EcoCfg", package_path="/Game/Data",
                                  asset_class=unreal.DataTable, factory=factory)

if dt is not None:
    # THERMAL-* 已决行（OPEN-0229，ADR-0028 第 9 条；↑ 需/24-equip-item §2.2.1/§2.2.2）。
    # 行值 = 需求层已决初值（非 ⛔ 猜测）；SourceRef 指向需求层小节。
    # kind 枚举值：BAND_EDGE=0 PERIOD=1 RATE=2 MULT=3 FLAG=4 CAP=5（EAnjiaoCfgKind 序数）。
    def row(rid, kind, subj, band, numer, denum, lower, upper, seconds, srcref, refs=None):
        r = {"Id": rid, "Kind": kind, "Subject": subj, "Band": band,
             "Numer": numer, "Denum": denum, "Lower": lower, "Upper": upper,
             "Seconds": seconds, "Flag": False, "RefRowIds": refs or [],
             "RoundingMode": 0, "SourceRef": srcref}
        return r

    thermal_rows = [
        # 环境需求档（群系；Numer=白天 CW 需求，Upper=夜间 CW 需求）。
        row("THERMAL-DEMAND-TEMPERATE-COMFORT", 5, "THERMAL", "DEMAND", 0, 1, 0, 1, 0, "需/24-equip-item §2.2.1 温带舒适"),
        row("THERMAL-DEMAND-TEMPERATE-COOL", 5, "THERMAL", "DEMAND", 2, 1, 0, 4, 0, "需/24-equip-item §2.2.1 温带凉"),
        row("THERMAL-DEMAND-SWAMP", 5, "THERMAL", "DEMAND", 3, 1, 0, 5, 0, "需/24-equip-item §2.2.1 沼泽湿冷"),
        row("THERMAL-DEMAND-DESERT", 5, "THERMAL", "DEMAND", 0, 1, 0, 5, 0, "需/24-equip-item §2.2.1 荒漠夜寒"),
        row("THERMAL-DEMAND-MOUNTAIN", 5, "THERMAL", "DEMAND", 4, 1, 0, 7, 0, "需/24-equip-item §2.2.1 山地高海拔"),
        row("THERMAL-DEMAND-FROSTPLAIN", 5, "THERMAL", "DEMAND", 6, 1, 0, 9, 0, "需/24-equip-item §2.2.1 极寒雪原"),
        row("THERMAL-DEMAND-FROSTSTORM", 5, "THERMAL", "DEMAND", 8, 1, 0, 9, 0, "需/24-equip-item §2.2.1 极寒风暴"),
        # 失温四档（Lower/Upper=缺口区间；RefRowIds 指向后果参数行）。
        row("THERMAL-BAND-0", 0, "THERMAL", "BAND", 0, 1, -1, 0, 0, "需/24-equip-item §2.2.2 略不足",
            ["ECO-THERMAL-VIGOR-PERIOD-0", "ECO-THERMAL-VIGOR-AMOUNT-0"]),
        row("THERMAL-BAND-1", 0, "THERMAL", "BAND", 0, 1, -3, -2, 0, "需/24-equip-item §2.2.2 中度",
            ["ECO-THERMAL-VIGOR-PERIOD-1", "ECO-THERMAL-VIGOR-AMOUNT-1", "ECO-THERMAL-REGEN-RATIO-1"]),
        row("THERMAL-BAND-2", 0, "THERMAL", "BAND", 0, 1, -5, -4, 0, "需/24-equip-item §2.2.2 重度",
            ["ECO-THERMAL-VIGOR-PERIOD-2", "ECO-THERMAL-VIGOR-AMOUNT-2", "ECO-THERMAL-SANITY-PERIOD-2", "ECO-THERMAL-SANITY-AMOUNT-2"]),
        row("THERMAL-BAND-3", 0, "THERMAL", "BAND", 0, 1, -1000, -6, 0, "需/24-equip-item §2.2.2 冻伤",
            ["ECO-THERMAL-HP-PERIOD-3", "ECO-THERMAL-HP-AMOUNT-3", "ECO-THERMAL-MOVE-RATIO-3"]),
        # 后果参数行（周期秒/量/比率；已决初值）。
        row("ECO-THERMAL-VIGOR-PERIOD-0", 1, "THERMAL", "VIGOR-PERIOD", 0, 1, 0, 0, 30, "需/24-equip-item §2.2.2 每30秒"),
        row("ECO-THERMAL-VIGOR-AMOUNT-0", 5, "THERMAL", "VIGOR-AMOUNT", 1, 1, 0, 0, 0, "需/24-equip-item §2.2.2 −1体力"),
        row("ECO-THERMAL-VIGOR-PERIOD-1", 1, "THERMAL", "VIGOR-PERIOD", 0, 1, 0, 0, 10, "需/24-equip-item §2.2.2 每10秒"),
        row("ECO-THERMAL-VIGOR-AMOUNT-1", 5, "THERMAL", "VIGOR-AMOUNT", 1, 1, 0, 0, 0, "需/24-equip-item §2.2.2 −1体力"),
        row("ECO-THERMAL-REGEN-RATIO-1", 3, "THERMAL", "REGEN-RATIO", 500, 1000, 0, 0, 0, "需/24-equip-item §2.2.2 恢复×0.5"),
        row("ECO-THERMAL-VIGOR-PERIOD-2", 1, "THERMAL", "VIGOR-PERIOD", 0, 1, 0, 0, 10, "需/24-equip-item §2.2.2 每10秒"),
        row("ECO-THERMAL-VIGOR-AMOUNT-2", 5, "THERMAL", "VIGOR-AMOUNT", 1, 1, 0, 0, 0, "需/24-equip-item §2.2.2 −1体力"),
        row("ECO-THERMAL-SANITY-PERIOD-2", 1, "THERMAL", "SANITY-PERIOD", 0, 1, 0, 0, 20, "需/24-equip-item §2.2.2 每20秒"),
        row("ECO-THERMAL-SANITY-AMOUNT-2", 5, "THERMAL", "SANITY-AMOUNT", 1, 1, 0, 0, 0, "需/24-equip-item §2.2.2 −1理智"),
        row("ECO-THERMAL-HP-PERIOD-3", 1, "THERMAL", "HP-PERIOD", 0, 1, 0, 0, 5, "需/24-equip-item §2.2.2 每5秒"),
        row("ECO-THERMAL-HP-AMOUNT-3", 5, "THERMAL", "HP-AMOUNT", 1, 1, 0, 0, 0, "需/24-equip-item §2.2.2 −1HP冻伤"),
        row("ECO-THERMAL-MOVE-RATIO-3", 3, "THERMAL", "MOVE-RATIO", 700, 1000, 0, 0, 0, "需/24-equip-item §2.2.2 移速−30%"),
        row("ECO-THERMAL-HYPOTHERMIA-WINDOW", 1, "THERMAL", "HYPOTHERMIA-WINDOW", 0, 1, 0, 0, 60, "需/24-equip-item §2.2.2 连续60秒"),
        row("ECO-THERMAL-MAXHP-DELTA", 5, "THERMAL", "MAXHP-DELTA", -20, 1, 0, 0, 0, "需/24-equip-item §2.2.2 HP上限−20"),
    ]
    # JSON 格式：[{"Name": rowid, ...fields}]（fill_data_table_from_json_string 约定）。
    json_rows = []
    for r in thermal_rows:
        entry = {"Name": r["Id"]}
        entry.update(r)
        json_rows.append(entry)
    json_str = json.dumps(json_rows, ensure_ascii=False)
    unreal.DataTableFunctionLibrary.fill_data_table_from_json_string(dt, json_str)
    unreal.EditorAssetLibrary.save_asset(eco_path)
    unreal.log(f"[C10] DT_EcoCfg filled {len(thermal_rows)} THERMAL rows (other groups 0 rows ⛔OPEN-0008).")
else:
    unreal.log_error("[C10] failed to create DT_EcoCfg.")

# ---- DT_MgcCfg（第十张技术配置表，0 行）----
mgc_path = "/Game/Data/DT_MgcCfg"
if unreal.EditorAssetLibrary.does_asset_exist(mgc_path):
    unreal.log("[C10] DT_MgcCfg already exists — skip (idempotent).")
else:
    factory = unreal.DataTableFactory()
    factory.set_editor_property("struct", unreal.AnjiaoMgcCfgRow.static_struct())
    dt = asset_tools.create_asset(asset_name="DT_MgcCfg", package_path="/Game/Data",
                                  asset_class=unreal.DataTable, factory=factory)
    if dt is not None:
        unreal.EditorAssetLibrary.save_asset(mgc_path)
        unreal.log("[C10] created DT_MgcCfg (0 rows; MGC-* 七组行 ⛔OPEN-0008/0021).")
    else:
        unreal.log_error("[C10] failed to create DT_MgcCfg.")