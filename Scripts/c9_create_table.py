# Anjiao · C9 建表脚本（编辑器内执行，经 mcp_call.py）。
# 建 DT_FacilityCfg / DT_FoodCfg 两张空表载体（LFS，0 行 ⛔OPEN-0008，行值归内容导入批次）。
# 用法：python -X utf8 Scripts/mcp_call.py Scripts/c9_create_table.py
# 手法同 C6/C7/C8：DataTableFactory.struct 须 static_struct() 的 UScriptStruct 对象。
import unreal

asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
tables = [
    ("DT_FacilityCfg", unreal.AnjiaoFacilityCfgRow.static_struct(), "FAC-* 八组行 + 三组 ⛔ 空列（SLOWDOWN/MEDICAL/RECOVERY），⛔OPEN-0008/0231/0232/0233"),
    ("DT_FoodCfg", unreal.AnjiaoFoodCfgRow.static_struct(), "FOOD-* 十二组行，⛔OPEN-0008"),
]
for name, row_struct, seam in tables:
    asset_path = "/Game/Data/" + name
    if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        unreal.log(f"[C9] {name} already exists — skip (idempotent).")
        continue
    factory = unreal.DataTableFactory()
    factory.set_editor_property("struct", row_struct)
    dt = asset_tools.create_asset(asset_name=name, package_path="/Game/Data",
                                  asset_class=unreal.DataTable, factory=factory)
    if dt is not None:
        unreal.EditorAssetLibrary.save_asset(asset_path)
        unreal.log(f"[C9] created {name} (0 rows; {seam}).")
    else:
        unreal.log_error(f"[C9] failed to create {name}.")