# Anjiao C8 · 经 MCP 在编辑器内创建 DT_ClassCfg / DT_ActionCfg 空表载体（行值留空 ⛔OPEN-0008/0016/0019，归内容导入批次）。
# 用法：python -X utf8 Scripts/mcp_call.py Scripts/c8_create_table.py
# 手法同 C5/C6/C7：DataTableFactory.struct 须 static_struct() 取 UScriptStruct 对象。
# DT_ClassCfg（69 §3.1，八组行）/ DT_ActionCfg（69 §3.2，六组行）是本层技术配置表（静态内容不进存档、不递增版本键）。
import unreal

asset_tools = unreal.AssetToolsHelpers.get_asset_tools()

tables = [
    ("DT_ClassCfg", unreal.AnjiaoClsCfgRow.static_struct(), "CLS-* 八组行值 ⛔OPEN-0008/0019"),
    ("DT_ActionCfg", unreal.AnjiaoActionCfgRow.static_struct(), "ACT-* 六组行值 ⛔OPEN-0008/0016"),
]

for name, row_struct, seam in tables:
    asset_path = "/Game/Data/" + name
    print("[C8] %s RowStruct 对象 = %s" % (name, row_struct.get_name()))
    if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        print("[C8] %s 已存在，跳过创建" % name)
        continue
    factory = unreal.DataTableFactory()
    factory.set_editor_property("struct", row_struct)
    dt = asset_tools.create_asset(
        asset_name=name,
        package_path="/Game/Data",
        asset_class=unreal.DataTable,
        factory=factory,
    )
    if dt is None:
        print("[C8] 错误：%s 创建失败" % name)
    else:
        unreal.EditorAssetLibrary.save_asset(asset_path)
        print("[C8] %s 创建并保存成功，行数=0（空表载体，%s）" % (name, seam))