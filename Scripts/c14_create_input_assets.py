# Anjiao · 最小玩测入口批（第五十九批）· Enhanced Input 资产创建（编辑器内执行，经 mcp_call.py）。
# [玩测脚手架] IMC_Playtest + IA_Move/IA_Attack/IA_Gather：键位为玩测占位（WASD/鼠标左键/E），
#   正式键位重映射 ⛔OPEN-0248 留接缝不代决；资产归 Content/Input/（LFS）。
# 用法：python -X utf8 Scripts/mcp_call.py Scripts/c14_create_input_assets.py
import unreal

asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
PKG = "/Game/Input"


def make_action(name, value_type, modifiers=None):
    path = PKG + "/" + name
    if unreal.EditorAssetLibrary.does_asset_exist(path):
        action = unreal.EditorAssetLibrary.load_asset(path)
        action.set_editor_property("value_type", value_type)  # 强制更新值类型（IA_Move Axis2D→Axis1D）
        action.set_editor_property("triggers", [])
        unreal.EditorAssetLibrary.save_asset(path)
        print("[C14] %s 已存在，值类型更新为 %s" % (name, value_type))
        return action
    factory = unreal.InputAction_Factory()
    action = asset_tools.create_asset(asset_name=name, package_path=PKG,
                                      asset_class=unreal.InputAction, factory=factory)
    if action is None:
        print("[C14] 错误：%s 创建失败" % name)
        return None
    action.set_editor_property("value_type", value_type)
    if modifiers:
        action.set_editor_property("modifiers", modifiers)
    unreal.EditorAssetLibrary.save_asset(path)
    print("[C14] %s 创建成功（value_type=%s）" % (name, value_type))
    return action


# ---- 三个 InputAction ----
# IA_Move：Axis2D（X=W/S 前后 / Y=A/D 左右；Static 根组件修复后 Axis2D 注入正常，⛔OPEN-0248）。
move = make_action("IA_Move", unreal.InputActionValueType.AXIS2D)
# IA_Attack / IA_Gather：Digital（bool 触发）。
attack = make_action("IA_Attack", unreal.InputActionValueType.BOOLEAN)
gather = make_action("IA_Gather", unreal.InputActionValueType.BOOLEAN)

# ---- IMC_Playtest：键位映射（玩测占位 ⛔OPEN-0248） ----
imc_path = PKG + "/IMC_Playtest"
if unreal.EditorAssetLibrary.does_asset_exist(imc_path):
    print("[C14] IMC_Playtest 已存在，加载复用")
    imc = unreal.EditorAssetLibrary.load_asset(imc_path)
else:
    factory = unreal.InputMappingContext_Factory()
    imc = asset_tools.create_asset(asset_name="IMC_Playtest", package_path=PKG,
                                   asset_class=unreal.InputMappingContext, factory=factory)

if imc is not None and move is not None and attack is not None and gather is not None:
    mappings = []

    def make_key(key_name):
        k = unreal.Key()
        k.set_editor_property("key_name", key_name)
        return k

    def add_mapping(action, key_name, modifiers=None):
        m = unreal.EnhancedActionKeyMapping()
        m.set_editor_property("action", action)
        m.set_editor_property("key", make_key(key_name))
        if modifiers:
            m.set_editor_property("modifiers", modifiers)
        mappings.append(m)

    # WASD → 二维轴（X=W/S 前后 / Y=A/D 左右；Axis2D 玩测占位，⛔OPEN-0248）。
    # W/S 直接落 X；A/D 经 Swizzle(YXZ) 把按键值转到 Y 轴。
    neg = unreal.InputModifierNegate()
    swizzle = unreal.InputModifierSwizzleAxis()
    swizzle.set_editor_property("order", unreal.InputAxisSwizzle.YXZ)
    add_mapping(move, "W")
    add_mapping(move, "S", [neg])
    add_mapping(move, "D", [swizzle])
    add_mapping(move, "A", [swizzle, neg])
    # 攻击 = 鼠标左键；采集 = E（玩测占位键位）。
    add_mapping(attack, "LeftMouseButton")
    add_mapping(gather, "E")

    # UE 5.8：mappings 属性已弃用，运行时读 DefaultKeyMappings（InputMappingContextMappingData.mappings）。
    dkm = imc.get_editor_property("default_key_mappings")
    dkm.set_editor_property("mappings", mappings)
    imc.set_editor_property("default_key_mappings", dkm)
    unreal.EditorAssetLibrary.save_asset(imc_path)
    print("[C14] IMC_Playtest 映射 %d 条（WASD/左键/E，玩测占位 ⛔OPEN-0248；DefaultKeyMappings 口径）" % len(mappings))
else:
    print("[C14] 错误：资产创建不完整，映射未写入")