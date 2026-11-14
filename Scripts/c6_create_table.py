# Anjiao C6 · 经 MCP 在编辑器内创建 DT_ItemCfg 空表载体（行值留空 ⛔OPEN-0008，归内容导入批次）。
# 用法：python -X utf8 Scripts/mcp_call.py Scripts/c6_create_table.py
# 手法同 C5 c5_create_table.py：DataTableFactory.struct 须 static_struct() 取 UScriptStruct 对象。
import unreal

asset_path = "/Game/Data/DT_ItemCfg"
row_struct = unreal.AnjiaoItemCfgRow.static_struct()
print("[C6] RowStruct 对象 = %s" % row_struct.get_name())

if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
    print("[C6] DT_ItemCfg 已存在，跳过创建")
else:
    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    factory = unreal.DataTableFactory()
    factory.set_editor_property("struct", row_struct)
    dt = asset_tools.create_asset(
        asset_name="DT_ItemCfg",
        package_path="/Game/Data",
        asset_class=unreal.DataTable,
        factory=factory,
    )
    if dt is None:
        print("[C6] 错误：DataTable 创建失败")
    else:
        unreal.EditorAssetLibrary.save_asset(asset_path)
        print("[C6] DT_ItemCfg 创建并保存成功，行数=0（空表载体）")