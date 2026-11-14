# C5 建 DT_CombatCfg 空表载体（行值留空 ⛔OPEN-0008，归内容导入批次）。
import unreal

asset_path = "/Game/Data/DT_CombatCfg"

# 取 UScriptStruct 对象（DataTableFactory.struct 需要对象而非 Python 结构类）。
row_struct = unreal.AnjiaoCombatCfgRow.static_struct()
print("[C5] RowStruct 对象 = %s" % row_struct.get_name())

if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
    print("[C5] DT_CombatCfg 已存在，跳过创建")
else:
    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    factory = unreal.DataTableFactory()
    factory.set_editor_property("struct", row_struct)
    dt = asset_tools.create_asset(
        asset_name="DT_CombatCfg",
        package_path="/Game/Data",
        asset_class=unreal.DataTable,
        factory=factory,
    )
    if dt is None:
        print("[C5] 错误：DataTable 创建失败")
    else:
        unreal.EditorAssetLibrary.save_asset(asset_path)
        print("[C5] DT_CombatCfg 创建并保存成功，行数=0（空表载体）")

loaded = unreal.EditorAssetLibrary.load_asset(asset_path)
if loaded:
    rs = loaded.get_editor_property("row_struct")
    print("[C5] 验证：资产存在，RowStruct=%s" % (rs.get_name() if rs else "None"))
else:
    print("[C5] 验证失败：资产无法加载")