# Anjiao C7 · 经 MCP 在编辑器内创建 DT_SaveCfg 空表载体（行值留空 ⛔OPEN-0008，归内容导入批次）。
# 用法：python -X utf8 Scripts/mcp_call.py Scripts/c7_create_table.py
# 手法同 C5/C6：DataTableFactory.struct 须 static_struct() 取 UScriptStruct 对象。
# DT_SaveCfg 是第十三张技术配置表（74 §4.1，SAVE-GATE-* 行组；静态内容不进存档、不递增版本键）。
import unreal

asset_path = "/Game/Data/DT_SaveCfg"
row_struct = unreal.AnjiaoSaveCfgRow.static_struct()
print("[C7] RowStruct 对象 = %s" % row_struct.get_name())

if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
    print("[C7] DT_SaveCfg 已存在，跳过创建")
else:
    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    factory = unreal.DataTableFactory()
    factory.set_editor_property("struct", row_struct)
    dt = asset_tools.create_asset(
        asset_name="DT_SaveCfg",
        package_path="/Game/Data",
        asset_class=unreal.DataTable,
        factory=factory,
    )
    if dt is None:
        print("[C7] 错误：DataTable 创建失败")
    else:
        unreal.EditorAssetLibrary.save_asset(asset_path)
        print("[C7] DT_SaveCfg 创建并保存成功，行数=0（空表载体，SAVE-GATE-* 行值 ⛔OPEN-0008）")